#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")

using Microsoft::WRL::ComPtr;
using namespace DirectX;

namespace 
{
	constexpr UINT WIDTH = 1100, HEIGHT = 700;
	constexpr float DEFAULT_DISTANCE = 10.0f;
	constexpr DXGI_FORMAT COLOR_FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM;
	constexpr DXGI_FORMAT DEPTH_FORMAT = DXGI_FORMAT_D24_UNORM_S8_UINT;

	void Check(HRESULT hr, const char* step)
	{
		if (FAILED(hr))
		{
			std::ostringstream s;
			
			s << step << "failed (HRESULT 0x" << std::hex << static_cast<unsigned long>(hr) << ")";

			throw std::runtime_error(s.str());
		}
	}

	struct Controls
	{
		bool perspective = true;
		bool playing = true;
		float angle = 0.0f;
		float distance = DEFAULT_DISTANCE;
		float yaw = 0.6f;
	} state;

	void ShowState(HWND window)
	{
		std::wostringstream s;

		s << L"Direct3D 11    |     " << (state.perspective ? L"Perspective" : L"Orthographic")
			<< L"    |    Distance" << state.distance << (state.playing ? L"    |    Rotating" : L"    |    Paused")
			<< L"    |    1 / 2    Space    Arrows    R    Esc";

		SetWindowTextW(window, s.str().c_str());
	}

	LRESULT CALLBACK WindowProc(HWND window, UINT msg, WPARAM key, LPARAM data)
	{
		switch (msg)
		{
			case WM_KEYDOWN:
				switch (key)
				{
					case '1': state.perspective = true; break;
					case '2': state.perspective = false; break;
					case VK_SPACE:
						if ((data & (1LL << 30)) == 0) state.playing = !state.playing;
						break;
					case VK_UP:		state.distance = std::max(6.0f, state.distance - 0.5f); break;
					case VK_DOWN:	state.distance = std::min(22.0f, state.distance + 0.5f); break;
					case VK_LEFT:		state.yaw -= 0.08f; break;
					case VK_RIGHT:	state.yaw += 0.08f; break;
					case 'R': state = Controls{}; break;
					case VK_ESCAPE: DestroyWindow(window); return 0;
					default: return DefWindowProcW(window, msg, key, data);
				}
			
				ShowState(window);

				return 0;
			case WM_DESTROY: PostQuitMessage(0); return 0;
		}
		return DefWindowProcW(window, msg, key, data);
	}

	HWND MakeWindow()
	{
		WNDCLASSW wc{};

		wc.hInstance = GetModuleHandleW(nullptr);
		wc.lpfnWndProc = WindowProc;
		wc.lpszClassName = L"DirectX11P_Wireframe";
		wc.hCursor = LoadCursor(nullptr, MAKEINTRESOURCEW(32512));

		if (!RegisterClassW(&wc)) Check(HRESULT_FROM_WIN32(GetLastError()), "RegisterClassW");
		
		constexpr DWORD style = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
		RECT rect{ 0, 0, static_cast<LONG>(WIDTH), static_cast<LONG>(HEIGHT) };

		if (!AdjustWindowRect(&rect, style, FALSE))
			Check(HRESULT_FROM_WIN32(GetLastError()), "AdjustWindowRect");

		HWND window = CreateWindowW(
			wc.lpszClassName, L"DirectX11P", style, CW_USEDEFAULT, CW_USEDEFAULT, 
			rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr, wc.hInstance, nullptr
		);

		if (!window) Check(HRESULT_FROM_WIN32(GetLastError()), "CreateWindowW");

		return window;
	}

	struct Vec3 { float x, y, z; };
	struct Vertex { Vec3 position, color; };
	static_assert(sizeof(Vertex) == 24 && offsetof(Vertex, color) == 12);

	struct Scene
	{
		std::vector<Vertex> vertices;
		unsigned cubeStart = 0;

		void Line(Vec3 a, Vec3 b, Vec3 color)
		{
			vertices.push_back({ a, color });
			vertices.push_back({ b, color });
		}

		Scene()
		{
			for (int i = -12; i <= 12; ++i)
			{
				if (i == 0) continue;

				const float t = static_cast<float>(i);
				const Vec3 color = i % 4 == 0 ? Vec3{ 0.24f, 0.34f, 0.43f } : Vec3{ 0.13f, 0.20f, 0.28f };
				
				Line({ -12, 0, t }, { 12, 0, t }, color);
				Line({ t, 0, -12 }, { t, 0, 12 }, color);
			}

			Line({ -12, 0, 0 }, { 0, 0, 0 }, { 0.45f, 0.18f, 0.20f });
			Line({ 0, 0, 0 }, { 12, 0, 0 }, { 1.0f, 0.30f, 0.27f });
			Line({ 0, 0, 0 }, { 0, 4, 0 }, { 0.27f, 1.0f, 0.55f });
			Line({ 0, 0, -12 }, { 0, 0, 0 }, { 0.12f, 0.28f, 0.55f });
			Line({ 0, 0, 0 }, { 0, 0, 12 }, { 0.22f, 0.60f, 1.0f });

			cubeStart = static_cast<unsigned>(vertices.size());
			constexpr Vec3 p[] = {
				{ -1, -1, -1 }, { 1, -1, -1 }, { 1, 1, -1 }, { -1, 1, -1 },
				{ -1, -1, 1 }, { 1, -1, 1 }, { 1, 1, 1 }, { -1, 1, 1 }
			};
			constexpr unsigned edges[][2] = {
				{0, 1}, {1, 2}, {2, 3}, {3, 0},
				{4, 5}, {5, 6}, {6, 7}, {7, 4},
				{0, 4}, {1, 5}, {2, 6}, {3, 7}
			};

			for (const auto& edge : edges)
				Line(p[edge[0]], p[edge[1]], { 1.0f, 0.91f, 0.65f });
		}
	};

	constexpr char Shader[] = R"(
		cbuffer Transform : register(b0) {row_major float4x4 wvp; };
		struct VertexOut 
		{
			float4 position : SV_POSITION;
			float3 color : COLOR0;
		};
		VertexOut VSMain(float3 pos : POSITION, float3 color :COLOR0)
		{
			VertexOut output;

			output.position = mul(float4(pos, 1.0f), wvp);
			output.color = color;

			return output;
		}
		float4 PSMain(VertexOut input) : SV_TARGET
		{
			return float4(input.color, 1.0f);
		}
	)";

	ComPtr<ID3DBlob> Compile(const char* entry, const char* profile)
	{
		ComPtr<ID3DBlob> code, messages;
		HRESULT hr  = D3DCompile(
			Shader, sizeof(Shader) - 1, "Wireframe.hlsl", nullptr, nullptr, entry, profile,
			D3DCOMPILE_ENABLE_STRICTNESS, 0, code.GetAddressOf(), messages.GetAddressOf()
		);

		if (messages) std::cerr << static_cast<const char*>(messages->GetBufferPointer());
		
		Check(hr, entry);

		return code;
	}

	class Renderer
	{
		ComPtr<ID3D11Device> device;
		ComPtr<ID3D11DeviceContext> context;
		ComPtr<IDXGISwapChain> swap;
		ComPtr<ID3D11Texture2D> back, multisampled;
		ComPtr<ID3D11RenderTargetView> target;
		ComPtr<ID3D11DepthStencilView> depth;
		ComPtr<ID3D11VertexShader> vs;
		ComPtr<ID3D11PixelShader> ps;
		ComPtr<ID3D11InputLayout> layout;
		ComPtr<ID3D11Buffer> vertices, transform;
		UINT cubeStart = 0;
		UINT cubeCount = 0;

		void CreateDevice(HWND window)
		{
			DXGI_SWAP_CHAIN_DESC desc{};

			desc.BufferDesc.Width = WIDTH;
			desc.BufferDesc.Height = HEIGHT;
			desc.BufferDesc.Format = COLOR_FORMAT;
			desc.SampleDesc.Count = 1;
			desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
			desc.BufferCount = 2;
			desc.OutputWindow = window;
			desc.Windowed = TRUE;
			desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

			constexpr D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
			auto create = [&](D3D_DRIVER_TYPE driver) {
				return D3D11CreateDeviceAndSwapChain(
					nullptr, driver, nullptr, 0, &level, 1, D3D11_SDK_VERSION, &desc, swap.ReleaseAndGetAddressOf(),
					device.ReleaseAndGetAddressOf(), nullptr, context.ReleaseAndGetAddressOf()
				);
			};
			const HRESULT hr = create(D3D_DRIVER_TYPE_HARDWARE);

			if (FAILED(hr))
			{
				std::cerr << "Hardware failed: 0x" << std::hex << static_cast<unsigned long>(hr) << std::dec << ". Trying WARP (CPU).\n";
				
				Check(create(D3D_DRIVER_TYPE_WARP), "WARP device");
				
				std::cout << "Renderer: WARP software\n";
			}
			else std::cout << "Renderer: D3D11 hardware\n";

			ComPtr<IDXGIFactory> factory;
			
			Check(swap->GetParent(IID_PPV_ARGS(factory.GetAddressOf())), "GetParent");
			Check(factory->MakeWindowAssociation(window, DXGI_MWA_NO_ALT_ENTER), "WindowAssociation");
		}

		void CreateTargets()
		{
			Check(swap->GetBuffer(0, IID_PPV_ARGS(back.GetAddressOf())), "GetBuffer");

			UINT colorLevels = 0;
			UINT depthLevels = 0;

			device->CheckMultisampleQualityLevels(COLOR_FORMAT, 4, &colorLevels);
			device->CheckMultisampleQualityLevels(DEPTH_FORMAT, 4, &depthLevels);

			D3D11_TEXTURE2D_DESC d{};

			d.Width = WIDTH;
			d.Height = HEIGHT;
			d.MipLevels = 1;
			d.ArraySize = 1;
			d.SampleDesc.Count = colorLevels && depthLevels ? 4u : 1u;

			if (d.SampleDesc.Count == 4)
			{
				d.Format = COLOR_FORMAT;
				d.BindFlags = D3D10_BIND_RENDER_TARGET;

				Check(device->CreateTexture2D(&d, nullptr, multisampled.GetAddressOf()), "MSAA texture");
			}

			std::cout << "Samples: " << d.SampleDesc.Count << '\n';

			Check(device->CreateRenderTargetView(multisampled ? multisampled.Get() : back.Get(), nullptr, target.GetAddressOf()), "Render target");

			d.Format = DEPTH_FORMAT;
			d.BindFlags = D3D10_BIND_DEPTH_STENCIL;

			ComPtr<ID3D11Texture2D> depthBuffer;
			
			Check(device->CreateTexture2D(&d, nullptr, depthBuffer.GetAddressOf()), "Depth buffer");
			Check(device->CreateDepthStencilView(depthBuffer.Get(), nullptr, depth.GetAddressOf()), "Depth view");

			D3D11_RASTERIZER_DESC raster{};

			raster.FillMode = D3D11_FILL_SOLID;
			raster.CullMode = D3D11_CULL_NONE;
			raster.DepthClipEnable = TRUE;
			raster.MultisampleEnable = d.SampleDesc.Count > 1;

			ComPtr<ID3D11RasterizerState> rs;

			Check(device->CreateRasterizerState(&raster, rs.GetAddressOf()), "Rasterizer");

			context->RSSetState(rs.Get());

			const D3D11_VIEWPORT viewport{ 0, 0, float(WIDTH), float(HEIGHT), 0, 1 };

			context->RSSetViewports(1, &viewport);
		}
		
		void CreatePipeline()
		{
			const auto v = Compile("VSMain", "vs_5_0");
			const auto p = Compile("PSMain", "ps_5_0");

			Check(device->CreateVertexShader(v->GetBufferPointer(), v->GetBufferSize(), nullptr, vs.GetAddressOf()), "Vertex shader");
			Check(device->CreatePixelShader(p->GetBufferPointer(), p->GetBufferSize(), nullptr, ps.GetAddressOf()), "Pixel shader");

			const D3D11_INPUT_ELEMENT_DESC elements[] = {
				{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
				{ "COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 }
			};

			Check(device->CreateInputLayout(elements, 2, v->GetBufferPointer(), v->GetBufferSize(), layout.GetAddressOf()), "Input layout");

			const Scene scene;

			cubeStart = scene.cubeStart;
			cubeCount = static_cast<UINT>(scene.vertices.size()) - cubeCount;

			D3D11_BUFFER_DESC b{};

			b.Usage = D3D11_USAGE_IMMUTABLE;
			b.ByteWidth = static_cast<UINT>(scene.vertices.size() * sizeof(Vertex));
			b.BindFlags = D3D11_BIND_VERTEX_BUFFER;

			D3D11_SUBRESOURCE_DATA initial{};

			initial.pSysMem = scene.vertices.data();

			Check(device->CreateBuffer(&b, &initial, vertices.GetAddressOf()), "Vertex buffer");
			
			b.Usage = D3D11_USAGE_DEFAULT;
			b.ByteWidth = sizeof(XMFLOAT4X4);
			b.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

			Check(device->CreateBuffer(&b, nullptr, transform.GetAddressOf()), "Constant buffer");

			const UINT stride = sizeof(Vertex), offset = 0;

			context->IASetInputLayout(layout.Get());
			context->IASetVertexBuffers(0, 1, vertices.GetAddressOf(), &stride, &offset);
			context->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_LINELIST);
			context->VSSetShader(vs.Get(), nullptr, 0);
			context->VSSetConstantBuffers(0, 1, transform.GetAddressOf());
			context->PSSetShader(ps.Get(), nullptr, 0);
		}

		void Draw(const XMMATRIX& wvp, UINT start, UINT count)
		{
			XMFLOAT4X4 matrix;

			XMStoreFloat4x4(&matrix, wvp);
			context->UpdateSubresource(transform.Get(), 0, nullptr, &matrix, 0, 0);
			context->Draw(count, start);
		}

		public:
			explicit Renderer(HWND window)
			{
				CreateDevice(window);
				CreateTargets();
				CreatePipeline();
			}

			void Frame()
			{
				constexpr float bg[] = { 0.035f, 0.055f, 0.090f, 1.0f };

				context->OMSetRenderTargets(1, target.GetAddressOf(), depth.Get());
				context->ClearRenderTargetView(target.Get(), bg);
				context->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);

				const float aspect = float(WIDTH) / float(HEIGHT);
				constexpr float fov = XMConvertToRadians(45.0f);		// TODO Check const / constexpr type
				const float elevation = 0.37f;
				const float horizontal = state.distance * std::cos(elevation);
				const auto eye = XMVectorSet(
					horizontal * std::sin(state.yaw), 1.3f + state.distance * std::sin(elevation), -horizontal * std::cos(state.yaw), 1
				);
				const auto view = XMMatrixLookAtLH(eye, XMVectorSet(0, 1.3f, 0, 1), XMVectorSet(0, 1, 0, 0));
				const float orthoHeight = 2.0f * DEFAULT_DISTANCE * std::tan(fov * 0.5f);
				const auto projection = state.perspective ?
					XMMatrixPerspectiveFovLH(fov, aspect, 0.1f, 100.0f) : XMMatrixOrthographicLH(orthoHeight * aspect, orthoHeight, 0.1f, 100.0f);
				const auto world = XMMatrixRotationY(state.angle) * XMMatrixTranslation(0, 1.3f, 0);

				Draw(view * projection, 0, cubeStart);
				Draw(world * view * projection, cubeStart, cubeCount);

				if (multisampled)
				{
					context->OMSetRenderTargets(0, nullptr, nullptr);
					context->ResolveSubresource(back.Get(), 0, multisampled.Get(), 0, COLOR_FORMAT);
				}

				const HRESULT hr = swap->Present(1, 0);

				if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET)
					Check(device->GetDeviceRemovedReason(), "Device removed");

				Check(hr, "Preset");

				if (hr == DXGI_STATUS_OCCLUDED) Sleep(50);
			}
	};
}

int main()
{
	try
	{
		HWND window = MakeWindow();
		Renderer renderer(window);

		ShowState(window);
		ShowWindow(window, SW_SHOW);

		std::cout << "1: perspective    |    2: orthographic    |    Space: pause/play\n"
			"Up/Down: distance    |    Left/Right: orbit    | R: reset    | Esc: exit\n";

		using Clock = std::chrono::steady_clock;
		auto previous = Clock::now();

		for (;;)
		{
			MSG m{};

			while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE))
			{
				if (m.message == WM_QUIT) return 0;

				TranslateMessage(&m);
				DispatchMessageW(&m);
			}

			if (IsIconic(window))
			{
				WaitMessage();
				previous = Clock::now();
				continue;
			}

			const auto now = Clock::now();
			const float dt = std::chrono::duration<float>(now - previous).count();

			previous = now;

			if (state.playing) state.angle = std::fmod(state.angle + std::min(dt, 0.1f) * 0.65f, XM_2PI);

			renderer.Frame();
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << '\n';
		MessageBoxA(nullptr, e.what(), "Direct3D 11", MB_ICONERROR);

		return 1;
	}
}