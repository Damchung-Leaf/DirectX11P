# 0.1 Environment Settings

### 0.1.1 Development Environment
| Category | Environment |
| :---- | :--- |
| OS | Windows 10/11 x64
| IDE | Visual Studio 2026 |
| Compiler | MSVC v145 (from Visual Studio Installer) |
| Language | C++20 |
| Graphics API | DirectX 11 |
| Shader Language | HLSL |
| Shader Model | 5.0 |

### 0.1.2 Visual Studio Installer
Visual Studio Installer를 이용하여 Visual Studio 2026의 구성 요소를 수정한다.  
DirectX 11 기반의 애플리케이션 실습을 위해, C++ 개발에 필요한 구성 요소를 추가한다.

**Workloads**

| Workload | Description |
| :--- | :--- |
| C++를 사용한 데스크톱 개발 | Windows 데스크톱 애플리케이션 개발 환경 구성 |
| C++를 사용한 게임 개발 | DirectX 및 그래픽스 개발 관련 도구 구성 |

**Individual Components**

| Component | Description | Required |
| :--- | :--- | :--- |
| MSVC x64/x86 Build Tools | C++ 소스코드 컴파일 및 빌드 | Required |
| Windows SDK | Windows API 및 DirectX 개발 지원 | Required |
| HLSL Tools | 셰이더 코드 작성 지원 | Recommended |
| Graphics Debugger and GPU Profiler | 그래픽스 디버깅 및 성능 분석 | Optional |
| C++ Profiling Tools | CPU 실행 성능 분석 | Optional |
| C++ AddressSanitizer | 메모리 관련 오류 검출 | Optional |

학습 환경의 일관성을 위해, 위 구성을 권장한다.
<br></br>
# 0.2 Project Settings
본 레포지토리에 포함된 코드를 이용하는 경우 다음 순서와 같이 진행한다.
> git clone https://github.com/Damchung-Leaf/DirectX11P.git

레포지토리를 추가한 디렉토리에서 DirectX11P.sln 파일을 실행하고, Chapter별로 구성된 솔루션을 확인한다.  
(또는 프로젝트/솔루션 열기를 통해서 진입)  

---

직접 프로젝트를 구성하는 경우 다음 순서와 같이 진행한다.
> Create a new project  
> → Blank solution  
> → Set project name  
> 
> Solution Explorer  
> → Add  
> → New Project  
> → Empty Project (C++)
>
> Project  
> → Add  
> → New Item  
> → C++ File

각 Chapter는 독립적인 실습 프로젝트로 구성하며, 하나의 솔루션에서 관리한다.  

| Component | Description |
| :--- | :--- |
| Solution | 여러 프로젝트를 관리하는 단위 |
| Project | 소스 코드와 빌드 설정을 관리하는 단위 |
| Directory | 실제 파일 시스템에서 사용하는 저장 단위 |

본 학습 과정에서는 기본적으로 Debug 구성을 사용하며, 실행 성능 및 최적화에 관련된 실험에서는 Release 구성을 사용한다.
<br></br>
# 0.3 Windows SDK
Windows SDK(Software Development Kit)는 Windows 개발에 필요한 헤더 파일과 라이브러리, 그리고 개발 도구를 제공한다.  
DirectX 개발에 필요한 주요 구성 요소는 Windows SDK에 포함되어 있으며, 별도의 Legacy DirectX SDK를 이용하지는 않는다.  

**Header**

| Header | Description |
| :--- | :--- |
| Windows.h | Windows API 및 윈도우 관리 |
| d3d11.h | Direct3D 11 API 및 인터페이스 |
| dxgi.h | 그래픽 어댑터 및 디스플레이 관리 |
| DirectXMath.h | 벡터 및 행렬 연산 |
| d3dcompiler.h | HLSL 셰이더 컴파일 |
| wrl/client.h | COM 객체의 수명 관리 |
| DirectXCollision.h | 충돌 및 공간 영역 검사 |
| DirectXColors.h | 사전 정의된 색상 상수 |

**Library**

| Library | Description |
| :--- | :--- |
| d3d11.lib | Direct3D 11 API 연결 |
| dxgi.lib | DXGI API 연결 |
| d3dcompiler.lib | HLSL 컴파일 관련 API 연결 |
| User32.lib | 윈도우, 메시지 및 사용자 입력 관련 API 연결 |
