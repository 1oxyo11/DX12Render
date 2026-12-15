#pragma once
#include "../Support/WinInclude.h"
#include "../Support/ComPointer.h"
class DXContext
{
public:
	bool Init();
	void Shutdown();

	inline ComPointer<ID3D12Device10>& GetDevice() {
		return m_device;
	}
	inline ComPointer<ID3D12CommandQueue>& GetCommandQueue() {
		return m_cmdQueue;
	}

private:
	ComPointer<ID3D12Device10> m_device;
	ComPointer<ID3D12CommandQueue> m_cmdQueue;

	ComPointer<ID3D12Fence1> m_fence;
	UINT64 m_fenceValue = 0;
public:
	// 删除拷贝构造函数和拷贝赋值运算符
	DXContext(const DXContext&) = delete;
	DXContext& operator=(const DXContext&) = delete;
	// 单例模式
	inline static DXContext& Get() {
		static DXContext instance;
		return instance;
	}
private:
	DXContext() = default;
};