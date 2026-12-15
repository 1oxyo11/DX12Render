#include "DXDebugLayer.h"

// 初始化调试层
bool DXDebugLayer::Init() {
#ifdef _DEBUG
	if(SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&m_d3d12Debug)))) {
		m_d3d12Debug->EnableDebugLayer();
		if(SUCCEEDED(DXGIGetDebugInterface1(0, IID_PPV_ARGS(&m_dxgiDebug)))) {
			m_dxgiDebug->EnableLeakTrackingForThread();
			return true;
		}
	}


#endif
	return false;
}

// 关闭调试层
void DXDebugLayer::Shutdown() {
#ifdef _DEBUG
	// 检查和汇报泄露问题
	if(m_dxgiDebug) {
		OutputDebugStringW(L"DXGI Reports living device objects:\n"); // 用于输出调试信息到输出窗口，确保在调用 ReportLiveObjects 之前有一个空的输出字符串，以便在调试器中正确显示报告
		m_dxgiDebug->ReportLiveObjects(DXGI_DEBUG_ALL, DXGI_DEBUG_RLO_FLAGS(DXGI_DEBUG_RLO_SUMMARY | DXGI_DEBUG_RLO_IGNORE_INTERNAL));
	}


	m_dxgiDebug.Release();// 释放 IDXGIDebug1 接口，我们使用的是我们写的Release
	m_d3d12Debug.Release();// 释放 ID3D12Debug6 接口
#endif
}
