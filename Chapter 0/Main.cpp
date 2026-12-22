#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <cmath>
#include <iostream>
#include <chrono>
#include <string>
#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"user32.lib")

using Microsoft::WRL::ComPtr;
using namespace DirectX;

bool mathLab() {
    const auto p = XMVectorSet(1, 2, 0, 1);
    const auto translation = XMMatrixTranslation(3, 0, 0);
    const auto scale = XMMatrixScaling(2, 2, 2);
    bool ok = true;
    auto check = [&](const char* label, const XMVECTOR& value, float x, float y, float z) {
        XMFLOAT3 v;
        XMStoreFloat3(&v, value);
        const bool pass = std::abs(v.x-x)<1e-5f && std::abs(v.y-y)<1e-5f && std::abs(v.z-z)<1e-5f;
        std::cout << label << " = (" << v.x << ", " << v.y << ", " << v.z
                  << ") " << (pass ? "PASS" : "CHECK") << '\n';
        ok = ok && pass;
    };
    check("point T", XMVector3TransformCoord(p,translation),4,2,0);
    check("direction T", XMVector3TransformNormal(p,translation),1,2,0);
    check("S then T", XMVector3TransformCoord(p,scale*translation),5,4,0);
    check("T then S", XMVector3TransformCoord(p,translation*scale),8,4,0);
    check("X cross Y", XMVector3Cross(XMVectorSet(1,0,0,0),XMVectorSet(0,1,0,0)),0,0,1);
    return ok;
}

int angle = 0;
LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM key, LPARAM data) {
    switch (msg) {
    case WM_KEYDOWN:
        if (key == VK_ESCAPE) DestroyWindow(hwnd);
        else if (key == VK_LEFT) angle = (angle + 345) % 360;
        else if (key == VK_RIGHT) angle = (angle + 15) % 360;
        else if (key == 'R') angle = 0;
        else return DefWindowProcW(hwnd,msg,key,data);
        return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd,msg,key,data);
}

int fail(const char* stage, HRESULT hr) {
    std::cerr << stage << " failed: 0x" << std::hex << static_cast<unsigned long>(hr) << '\n';
    return 1;
}

int main(int argc, char** argv) {
    if (!mathLab()) return 1;
    if (argc > 1 && std::string(argv[1]) == "--math") return 0;
    WNDCLASSW wc{};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpfnWndProc = windowProc;
    wc.lpszClassName = L"DX11MathLab";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassW(&wc)) return fail("RegisterClass", HRESULT_FROM_WIN32(GetLastError()));
    HWND hwnd = CreateWindowW(wc.lpszClassName,L"DX11",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,
        CW_USEDEFAULT,CW_USEDEFAULT,800,450,nullptr,nullptr,wc.hInstance,nullptr);
    if (!hwnd) return fail("CreateWindow",HRESULT_FROM_WIN32(GetLastError()));

    DXGI_SWAP_CHAIN_DESC desc{};
    desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.OutputWindow = hwnd;
    desc.Windowed = TRUE;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain> chain;
    const D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
    auto create = [&](D3D_DRIVER_TYPE driver) {
        return D3D11CreateDeviceAndSwapChain(nullptr,driver,nullptr,0,&level,1,D3D11_SDK_VERSION,
            &desc,chain.ReleaseAndGetAddressOf(),device.ReleaseAndGetAddressOf(),nullptr,
            context.ReleaseAndGetAddressOf());
    };
    HRESULT hr = create(D3D_DRIVER_TYPE_HARDWARE);
    if (FAILED(hr)) {
        std::cout << "Hardware unavailable (0x" << std::hex << static_cast<unsigned long>(hr)
                  << std::dec << "), trying WARP.\n";
        hr = create(D3D_DRIVER_TYPE_WARP);
        if (FAILED(hr)) return fail("WARP",hr);
        std::cout << "WARP (software)\n";
    } else std::cout << "Hardware D3D11\n";
    ComPtr<ID3D11Texture2D> buffer;
    hr = chain->GetBuffer(0,IID_PPV_ARGS(buffer.GetAddressOf()));
    if (FAILED(hr)) return fail("GetBuffer",hr);
    ComPtr<ID3D11RenderTargetView> target;
    hr = device->CreateRenderTargetView(buffer.Get(),nullptr,target.GetAddressOf());
    if (FAILED(hr)) return fail("CreateRenderTargetView",hr);

    ShowWindow(hwnd,SW_SHOW);
    int last = -1;
    const auto start = std::chrono::steady_clock::now();
    for (;;) {
        MSG m{};
        while (PeekMessageW(&m,nullptr,0,0,PM_REMOVE)) {
            if (m.message == WM_QUIT) return 0;
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        if (IsIconic(hwnd)) { WaitMessage(); continue; }
        const auto n = XMVectorSet(1,0,0,0);
        const auto light = XMVector3TransformNormal(n,XMMatrixRotationZ(XMConvertToRadians(float(angle))));
        const float dot = XMVectorGetX(XMVector3Dot(n,light));
        const float brightness = XMVectorGetX(XMVectorSaturate(XMVectorReplicate(dot)));
        if (last != angle) {
            double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
            std::cout << seconds << "s | deg=" << angle << " dot=" << dot << " brightness=" << brightness << std::endl;
            std::wstring title = L"Left / Right: 15 deg | R: reset | Esc: exit | " +
                std::to_wstring(angle) + L" deg | dot=" + std::to_wstring(dot);
            SetWindowTextW(hwnd,title.c_str());
            last = angle;
        }
        const float color[] = {0.04f,0.08f+0.55f*brightness,0.14f+0.80f*brightness,1.0f};
        context->ClearRenderTargetView(target.Get(),color);
        hr = chain->Present(1,0);
        if (FAILED(hr)) return fail("Present",hr);
        if (hr == DXGI_STATUS_OCCLUDED) Sleep(50);
    }
}
