#pragma once

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_dx11.h"
#include <Windows.h>
#include "window.hpp"
#include <d3d11.h>

class ImguiManager
{
public:
	ImguiManager() = default;
	
	~ImguiManager();

	void InitalizeImgui(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* immediateContext, Window& windowRef);

	void imguiAtFrameStart();
	void imguiAtFrameEnd();

private:

};