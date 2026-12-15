# DX12Render

基于 DirectX 12 的渲染器学习项目（C++20 / Visual Studio 2022）。

当前处于初始化骨架阶段：完成 D3D12 设备、命令队列与 Fence 的创建和释放；Debug 配置下自动开启 D3D12 调试层与 DXGI 存活对象泄漏追踪。尚未创建窗口、交换链与渲染目标，程序运行后即正常退出。

## 环境要求

- Windows 10 / 11 x64
- Visual Studio 2022（平台工具集 v143，C++20 标准）
- Windows SDK（工程使用 `WindowsTargetPlatformVersion = 10.0`）
- 支持 DirectX 12 Feature Level 12.1 的显卡（`D3D12CreateDevice` 以 `D3D_FEATURE_LEVEL_12_1` 创建设备）
- 调试层需要安装「图形工具」可选功能：设置 → 系统 → 可选功能 → 图形工具（Graphics Tools）

## 构建与运行

1. 用 Visual Studio 2022 打开 `DX12Render.sln`
2. 选择 `x64` 平台及 `Debug`（或 `Release`）配置，生成并运行（F5）
3. `Debug` 配置下输出窗口会显示 D3D12 Debug Layer 的校验信息，退出时 DXGI 打印存活对象报告；`Release` 配置下调试层相关代码不参与编译

## 项目结构

```
DX12Render/
├─ main.cpp                    程序入口：初始化调试层 → 初始化 DXContext → 关闭
├─ D3D/
│  ├─ DXContext.h / .cpp       D3D12 上下文单例（设备、命令队列、Fence）
├─ Debug/
│  ├─ DXDebugLayer.h / .cpp    D3D12 调试层 + DXGI 泄漏追踪（仅 _DEBUG 生效）
├─ Support/
│  ├─ WinInclude.h             Windows.h / d3d12.h / dxgi1_6.h 统一包含（NOMINMAX）
│  └─ ComPointer.h             COM 智能指针模板（Ludwig Fuechsl，Unlicense 公有领域）
├─ DX12Render.sln
└─ DX12Render.vcxproj
```

## 模块说明

### DXContext（`D3D/DXContext.h/.cpp`）

- Meyers 单例（`DXContext::Get()`），删除拷贝构造与拷贝赋值
- `Init()` 依次执行：
  1. `D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_1, IID_PPV_ARGS(&m_device))` —— 创建设备 `ID3D12Device10`
  2. `CreateCommandQueue` —— `DIRECT` 类型、高优先级命令队列 `ID3D12CommandQueue`
  3. `CreateFence` —— 围栏 `ID3D12Fence1`（初值 `m_fenceValue = 0`），为后续 CPU/GPU 同步预留
- `Shutdown()` 依次释放命令队列与设备
- `GetDevice()` / `GetCommandQueue()` 向外部暴露接口

### DXDebugLayer（`Debug/DXDebugLayer.h/.cpp`）

- Meyers 单例，仅在 `_DEBUG` 下生效
- `Init()`：`D3D12GetDebugInterface` → `ID3D12Debug6::EnableDebugLayer()`；`DXGIGetDebugInterface1` → `IDXGIDebug1::EnableLeakTrackingForThread()`
- `Shutdown()`：`ReportLiveObjects(DXGI_DEBUG_ALL, SUMMARY | IGNORE_INTERNAL)` 输出存活对象摘要，随后释放两个调试接口
- `Release` 构建下 `Init()` / `Shutdown()` 为空操作

### ComPointer（`Support/ComPointer.h`）

轻量 COM 智能指针模板：构造、拷贝、移动时自动管理引用计数；支持 `operator->`、`operator&`（配合 `IID_PPV_ARGS` 作输出参数）、`QueryInterface`、`Release` 等。文件头声明为 Unlicense（公有领域），作者 Ludwig Fuechsl。

### WinInclude.h（`Support/WinInclude.h`）

定义 `NOMINMAX` 并集中包含 `<Windows.h>`、`<d3d12.h>`、`<dxgi1_6.h>`；`_DEBUG` 下额外包含 `<d3d12sdklayers.h>`、`<dxgidebug.h>`。

## 运行行为

`main()` 顺序：`DXDebugLayer::Get().Init()` → `DXContext::Get().Init()` → `DXContext::Get().Shutdown()` → `DXDebugLayer::Get().Shutdown()`。当前没有窗口与渲染循环，用于验证 D3D12 初始化链路。

## 后续计划

- [x] D3D12 设备 / 命令队列 / Fence
- [x] Debug Layer 与 DXGI 泄漏追踪
- [ ] 窗口与交换链（DXGI Swap Chain）
- [ ] 命令分配器 / 命令列表
- [ ] 渲染目标视图（RTV）与清屏
- [ ] 根签名、PSO 与第一个三角形
- [ ] 网格 / 常量缓冲 / 相机

## 说明

- 仓库忽略 Visual Studio 构建产物（`.vs/`、`x64/`、`*.user` 等），克隆后在本地重新生成即可
- `Support/ComPointer.h` 为第三方公有领域代码（Unlicense）
