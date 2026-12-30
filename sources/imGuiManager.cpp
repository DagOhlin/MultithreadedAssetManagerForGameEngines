#include "imguiManager.hpp"



ImguiManager::~ImguiManager() {
	ImGui_ImplDX11_Shutdown();
	
    ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();
}

void ImguiManager::InitalizeImgui(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* immediateContext, Window& windowRef) {
	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	//io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	//io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
	//io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch

	// Setup Platform/Renderer backends
	
    ImGui_ImplSDL3_InitForD3D(windowRef.getSDLWindow());
	ImGui_ImplDX11_Init(device, immediateContext);

	ImGui::SetNextWindowSize(ImVec2(400, 250));
}

void ImguiManager::imguiAtFrameStart() {
	// (Your code process and dispatch Win32 messages)
// Start the Dear ImGui frame
	ImGui_ImplDX11_NewFrame();
    ImGui_ImplSDL3_NewFrame();
	ImGui::NewFrame();
	//ImGui::ShowDemoWindow(); // Show demo window! :)

	ImGui::SetNextWindowSize(ImVec2(700, 300));

	bool isOn = true;
	ImGui::Begin("Memory Visualization", &isOn);
	//ImGuiWindowFlags_AlwaysHorizontalScrollbar
}

void ImguiManager::imguiAtFrameEnd() {
	ImGui::End();

	// Rendering
// (Your code clears your framebuffer, renders your other stuff etc.)
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	// (Your code calls swapchain's Present() function)
}