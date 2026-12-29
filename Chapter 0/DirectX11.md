# 0.4 DirectX 11

### 0.4.1 DirectX
**DirectX**는 Microsoft에서 제공하는 멀티미디어 애플리케이션 개발을 위한 API(Application Programming Interface)의 집합이다.
게임과 같은 멀티미디어 애플리케이션에서는 그래픽스 연산, 오디오 출력, 사용자 입력 등 다양한 하드웨어 자원을 활용한다.
그러나 하드웨어는 제품에 따라 서로 다른 구조와 동작 방식을 가지므로, 개발자가 개별 하드웨어의 특성을 모두 고려하여 프로그램을 구현하는 과정에는 상당한 복잡성이 발생한다.
DirectX는 이러한 하드웨어 기능을 활용하기 위한 공통 인터페이스를 제공하며, 개발자가 하드웨어에 종속적인 구현의 상당 부분을 추상화하여 애플리케이션을 개발할 수 있도록 지원한다.

| Component | Description |
| :--- | :--- |
| Direct3D | 3차원 그래픽스 렌더링 및 GPU 연산 |
| Direct2D | 2차원 벡터 그래픽스 렌더링 |
| DirectWrite | 글꼴 및 텍스트 렌더링 |
| DXGI | 그래픽 어댑터 및 디스플레이 관리 |
| DirectXMath | 벡터 및 핵렬 기반 수학 연산 |
| XAudio2 | 오디오 처리 |
| XInput | 게임 컨트롤러 입력 처리 |

본 학습 과정에서는 Direct3D 11, DXGI, DirectXMath를 중심으로 컴퓨터 그래픽스의 동작 원리를 학습하며,  
HLSL을 활용하여 GPU에서 수행되는 셰이더 프로그램을 구현한다.

### 0.4.2 Direct3D
Direct3D는 다음과 같이 개별된 역할을 수행한다.

| Component | Description |
| :--- | :--- |
| Resource Management | 버퍼 및 텍스처와 같은 그래픽 자원 생성 및 관리 |
| Pipline Configuration | 렌더링에 필요한 각 단계의 상태 설정 |
| Shader Management | GPU에서 실행할 셰이더 객체 생성 및 연결 |
| Drawing | 그래픽 객체의 렌더링 명령 전달 |
| Computing | GPU를 활용한 범용 병렬 연산 명령 전달 |

### 0.4.3 Graphics API
Grpahics API는 애플리케이션에서 시각화되는 그래픽스 연산을 지원하며, 관리 주체에 따라 다른 API를 이용한다.

| Graphics API | Managing Entity | Description |
| :--- | :--- | :--- |
| Direct3D | Microsoft | Windows 및 Microsoft 플랫폼 중심 |
| OpenGL | Khronos Group | 다양한 플랫폼에서 활용되는 그래픽스 API |
| Vulkan | Khronos Group | 명시적인 GPU 제어 및 크로스 플랫폼 지원 |
| Metal | Apple | Apple 플랫폼을 위한 그래픽스 및 연산 API |

### 0.4.4 DirectX 11
DirectX의 11에서는 하위 기술이 도입되거나 확장된다.

| Operation | Description |
| :--- | :--- |
| Tessellation | GPU에서 기하 구조를 세분화 |
| Compute Shader | GPU 기반 범용 병렬 연산 |
| Shader Model 5.0 | 확장된 셰이더 프로그래밍 기능 |
| Multithreading | 멀티스레드 기반 명령 기록 지원 |
| Dynamic Shader Linkage | 셰이더의 동적 연결 지원 |

DirectX 11의 다음 세대인 DirectX 12는 CPU와 GPU 사이의 동기화 및 리소스 상태 관리와 관련된 개발자의 책임이 확대되며,  
초기 DirectX에 대한 이해와 컴퓨터 그래픽스의 수학적 원리, 렌더링 파이프라인 및 셰이더 프로그래밍을 중심으로  
학습하기 위해 DirectX 11을 이용한다.
<br></br>
# 0.5 Graphics Architecture

### 0.5.1 Process Unit
컴퓨터 그래픽스에서는 CPU(Central Process Unit)과 GPU(Graphics Process Unit)에서 목적에 따라 수행하는 역할이 다르다.

| Component | CPU | GPU |
| :--- | :--- | :--- |
| 설계 목적 | 다양한 작업 및 제어 흐름 처리 | 대규모 병렬 연산 처리 |
| 연산 특성 | 복잡한 분기 및 순차 의존성 처리에 유리 | 반복적이고 독립적인 연산의 처리량 확보에 유리 |
| 게임 로직 | 주로 담당 | 일부 연산 수행 가능 |
| 그래픽스 | 데이터 및 명령 준비 | 정점 처리, 레스터화, 픽셀 연산 등 |

CPU는 캐릭터 상태 관리나 입력 처리 등을 수행하는 반면, GPU에서는 화면에 투영되는 셰이딩, 파티클, 영상 처리 작업을 수행한다.

### 0.5.2 Direct3D Architecture
Direct3D의 동작 구조는 다음과 같이 구성된다.

```mermaid
flowchart TD
	A["Application (C++)"]
	B["Direct3D 11 API"]
	C["Direct3D Runtime"]
	D["Graphics Driver"]
	E["GPU"]
	F["Graphics Resources"]
	G["Rendering Result"]

	A --> B
	B --> C
	C --> D
	D --> E
	E <--> F
	E --> G
```

Direct3D 동작에 대해서, 하위 객체들을 주로 이용한다.

| Object | Interface | Description |
| :--- | :--- | :--- |
| Adapter | IDXGIAdapter | 그래픽 어댑터 |
| Device | ID3D11Device | 그래픽 자원 및 객체 생성 |
| Device Context | ID3D11DeviceContext | 렌더링 상태 설정 및 명령 전달 |
| Swap Chain | IDXGISwapChain | 화면 표시용 버퍼 관리 |
| Render Target View | ID3D11RenderTargetView | 렌더링 대상 자원에 대한 접근 제공 |
| Depth Stencil View | ID3D11DepthStencilView | 깊이 및 스텐실 자원에 대한 접근 제공 |

### 0.5.3 Graphics Resources
컴퓨터 그래픽스에서 디스플레이 화면으로 출력하는 과정까지 이용되는 주요 개념은 다음과 같다.

| Resource | Description | 
| :--- | :--- |
| Vertex Buffer | 정점 데이터 저장 |
| Index Buffer | 정점의 연결 순서 저장 |
| Constant Buffer | 셰이더에서 참조할 상수 데이터 저장 | 
| Texture | 이미지 및 다차원 데이터 저장 |

> SRV: Shader Resource View  
> RTV: Render Target View  
> DSV: Depth Stencil View  
> UAV : Unordered Access View  

디스플레이에서 렌더링 결과를 텍스처에 저장하고, 후처리 과정에 활용하는 구조는 다음과 같은 예시로 나타낼 수 있다.   
이러한 과정은 같은 텍스처 자원이라도 생성 설정을 구성하면 렌더링 결과를 기록하는 대상과 셰이더에서 읽는 대상으로 활용할 수 있음을 보인다.  

```mermaid
flowchart LR
	A["Rendering Pass"]
	B["RTV"]
	C["Texture Resource"]
	D["SRV"]
	E["Post Processing"]

	A ---> B
	B ---> C
	C ---> D
	D ---> E

```

### 0.5.4 Rendering Pipeline
컴퓨터 그래픽스에서 디스플레이에 시각화하는 기본적인 렌더링 파이프라인은 다음과 같다.  

```mermaid
flowchart TD
	A["Input Assembler"]
	B["Vertex Shader"]
	C["Hull Shader"]
	D["Tessellator"]
	E["Domain Shader"]
	F["Geometry Shader"]
	G["Rasterizer"]
	H["Pixel Shader"]
	I["Output Merger"]
	J["Render Target"]

	A --> B
	B -. 생략 가능 .-> F
	B --> C --> D --> E
	E --> F
	F --> G
	B -. 기본 경로 .-> G
	E -.-> G
	G --> H --> I --> J
```

| Component | Description |
| :--- | :--- |
| Input Assembler(IA) | 정점 데이터 및 기하 구조 구성 |
| Vertex Shader(VS) | 정점 단위의 연산 |
| Hull Shader(HS) | 테셀레이션 관련 제어 정보 계산 |
| Tessellator | 패치의 세분화 |
| Domain Shader(DS) | 세분화된 위치에 대한 정점 정보 계산 |
| Geometry Shader(GS) | 기하 구조의 생성 및 변형 |
| Rasterizer | 기하 구조를 화면상의 샘플로 변환 |
| Pixel Shader(PS) | 픽셀 단위의 출력값 계산 |
| Output Merger(OM) | 깊이, 스텐실, 블렌딩 등을 반영한 출력 처리 |

### 0.5.5 Shader

Shader는 GPU에서 실행되는 프로그램으로, 정점의 위치 변환, 표면의 색상 계산, 
기하 구조의 변경 및 범용 병렬 연산 등의 작업을 수행한다.  
Direct3D에서는 HLSL(High-Level Shading Language)을 활용하여 각 셰이더 단계에서 실행할 프로그램을 작성할 수 있다.  

**Pixel Shader Example**
``` HLSL
# HLSL Language
float4 PixelShader() : SV_TARGET
{
	return float4(1.0f, 0.0f, 0.0f, 1.0f);
}
```
<br></br>
# 0.6 Feature Level

컴퓨터 그래픽을 디스플레이하는 단계에서, API Version, Feature Level(기능 수준), Shader 등을 명확하게 구분하는 것이 중요하다.  

| Component | Description | Example |
| :--- | :--- | :--- |
| API Version | 사용하는 그래픽스 인터페이스의 버전 | Direct3D 11 |
| Feature Level | 장치가 보장하는 그래픽스 기능의 집합 | 11_0 |
| Shader Language | 셰이더를 작성하는 언어 | HLSL |
| Shader Model | 셰이더가 지원하는 기능 및 명령의 규격 | 5.0 |
| Shader Profile | 컴파일 대상 셰이더 단계와 모델 | vs_5_0, ps_5_0 |

즉, 현재 활용하는 API와 그 기능 수준, 그리고 지원하는 언어 종류와 규격을 맞추지 않는다면,
필요한 기능과 동작을 구성하거나 수행할 수 없다.  

-> DirectX 12를 지원하는 GPU에서는 Direct3D 11도 지원하는 하위호환 지원이 가능하나,  
&emsp; 반대로 DirectX 11을 지원하는 GPU에서는 Direct3D 12를 지원하지 않거나, 최적화에서 문제를 발생시킬 수 있다.  
-> Direct3D 11의 기능 수준은 11_0에만 국한되지 않으며, 하위 버전의 경우, 해당 버전에 맞게 구성을 조정해야한다.  

기능 수준은 특정 그래픽 기능의 지원 여부를 나타내는 것이므로, GPU의 성능 등급을 의미하지 않는다.  
-> 즉, 동일한 기능 수준을 지원하는 GPU에서도 렌더링 성능과 처리 시간은 서로 다를 수 있다.  