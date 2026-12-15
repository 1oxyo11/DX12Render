#pragma once
#include "../Support/WinInclude.h"
#include "../Support/ComPointer.h"
class DXDebugLayer
{
public:
	bool Init();
	void Shutdown();
private:
#ifdef _DEBUG
	ComPointer<ID3D12Debug6> m_d3d12Debug;
	ComPointer<IDXGIDebug1> m_dxgiDebug;
#endif
public:
	// 删除拷贝构造函数和拷贝赋值运算符
	DXDebugLayer(const DXDebugLayer&) = delete;
	DXDebugLayer& operator=(const DXDebugLayer&) = delete;
	// 单例模式
	inline static DXDebugLayer& Get() {
		static DXDebugLayer instance;
		return instance;
	}
private:
	DXDebugLayer() = default;
};