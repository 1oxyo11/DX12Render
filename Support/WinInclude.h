#pragma once


// 这个宏的主要作用是防止 Windows.h 中定义的 min 和 max 宏与 C++ 标准库中的 std::min 和 std::max 函数发生冲突。
// 同时防止你自己写的跟它冲突
#define NOMINMAX

// Windows API的核心，提供了创建窗口的函数，处理消息循环等等
#include <Windows.h>
// Direct3D 12 的核心接口定义。包含了创建设备、命令列表、资源（Buffer / Texture）、管线状态对象（PSO）等所有底层渲染相关的类和接口
#include<d3d12.h>
// DXGI（DirectX Graphics Infrastructure）的接口。它负责处理与窗口系统交互的部分，最核心的就是交换链（Swap Chain），也就是把渲染好
// 的画面显示到屏幕上的机制。引入 1_6 版本是为了使用较新的特性（如支持撕裂同步等）。
#include<dxgi1_6.h>

// 下面的include都是在调试中用的，所以会被包含在_DEBUG宏下
#ifdef _DEBUG
// 包含了 D3D12 的调试层接口（ID3D12Debug）。它允许你在运行时开启 D3D12 的 Debug Layer，这个功能会极其严格地检查你的 API 调用，如果
// 显存泄漏、资源状态转换错误，它会在输出窗口打印出非常详细的报错信息。
#include <d3d12sdklayers.h>
// DXGI 的调试接口。主要用于在程序退出时，检查是否有未释放的 COM 对象（比如 RenderTarget、Texture 等）。如果忘记 Release()，它会在
// 控制台报出内存泄漏警告。
#include<dxgidebug.h>
#endif