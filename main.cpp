#include "Support/WinInclude.h"
#include "Support/ComPointer.h"
#include "Debug/DXDebugLayer.h"
#include "D3D/DXContext.h"
#include<iostream>

int main()
{
	DXDebugLayer::Get().Init();
	if (DXContext::Get().Init()) {


		DXContext::Get().Shutdown();
	}
	
	DXDebugLayer::Get().Shutdown();
}