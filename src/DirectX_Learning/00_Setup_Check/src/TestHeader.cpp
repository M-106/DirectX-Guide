#include "TestHeader.h"

#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl/client.h>

#include <dxcapi.h>

// #include <DirectXTK12/SpriteBatch.h>
#include "SpriteBatch.h"

#include "imgui.h"
#include "backends/imgui_impl_dx12.h"
#include "backends/imgui_impl_win32.h"

#include <iostream>



using Microsoft::WRL::ComPtr;

bool TestApp::initialize() {
	std::cout << "--------------\nStarting Direct X Test\n" << std::endl;



	// --- DXGI Factory ---
	ComPtr<IDXGIFactory4> factory;

	HRESULT hr = CreateDXGIFactory(IID_PPV_ARGS(&factory));

	if (FAILED(hr)) {
		std::cout << "Failed to create DXGI Factory." << std::endl;
		return false;
	}

	std::cout << "DXGI Factory created." << std::endl;



	// --- D3D12 Device ---
	ComPtr<ID3D12Device> device;

	hr = D3D12CreateDevice(
		nullptr,
		D3D_FEATURE_LEVEL_11_0,
		IID_PPV_ARGS(&device)
	);

	if (FAILED(hr)) {
		std::cout << "Failed to create D3D12 Device." << std::endl;
		return false;
	}

	std::cout << "D3D12 Device created." << std::endl;



	// --- DXC Compiler ---
	ComPtr<IDxcUtils> dxcUtils;

	hr = DxcCreateInstance(
		CLSID_DxcUtils,
		IID_PPV_ARGS(&dxcUtils)
	);

	if (FAILED(hr)) {
		std::cout << "Failed to create DXC Utils." << std::endl;
		return false;
	}

	std::cout << "DXC initialized." << std::endl;



	// --- ImGUI ---
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& io = ImGui::GetIO();
	(void)io;

	std::cout << "ImGUI initialized." << std::endl;



	// --- DirectXTK12 ---
	std::cout << "DirectXTK12 headers linked" << std::endl;
	std::cout << "\nEverything works correctly (^* . *^)\n--------------" << std::endl;

	return true;
}






