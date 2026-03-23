

#include "imgui/imgui.h"

#include "stdafx.hpp"
#include <GL/gl.h>

#include "modules/ClientDLL.hpp"
#include "globals.h"
#include "imgui/backends/imgui_impl_opengl2.h"
#include "imgui/backends/imgui_impl_opengl2.cpp"

#include "hud_custom.hpp"

#include "cvars.hpp"

#include <map>

void ImGui_ImplBXT_Init() {
	static bool bInit = false;
	if (bInit)
		return;
	bInit = true;
	ImGuiIO& io = ImGui::GetIO();
	io.BackendPlatformName = "GENERIC";
	io.IniFilename = NULL;

	io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;

	ImGuiPlatformIO& platform_io = ImGui::GetPlatformIO();

	ImGui_ImplOpenGL2_Init();

	ImVec4* colors = ImGui::GetStyle().Colors;
	colors[ImGuiCol_Text] = ImVec4(1.00f, 0.71f, 0.12f, 1.00f);
	colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
	colors[ImGuiCol_WindowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.80f);
	colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_PopupBg] = ImVec4(0.08f, 0.08f, 0.08f, 0.94f);
	colors[ImGuiCol_Border] = ImVec4(0.39f, 0.39f, 0.39f, 0.50f);
	colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_FrameBg] = ImVec4(0.20f, 0.20f, 0.20f, 0.48f);
	colors[ImGuiCol_FrameBgHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.40f);
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.16f, 0.24f, 0.00f, 0.67f);
	colors[ImGuiCol_TitleBg] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
	colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
	colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
	colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.53f);
	colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
	colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.41f, 0.41f, 0.41f, 1.00f);
	colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
	colors[ImGuiCol_CheckMark] = ImVec4(1.00f, 0.71f, 0.12f, 1.00f);
	colors[ImGuiCol_SliderGrab] = ImVec4(0.39f, 0.39f, 0.39f, 0.85f);
	colors[ImGuiCol_SliderGrabActive] = ImVec4(0.39f, 0.39f, 0.39f, 1.00f);
	colors[ImGuiCol_Button] = ImVec4(0.39f, 0.39f, 0.39f, 0.40f);
	colors[ImGuiCol_ButtonHovered] = ImVec4(0.59f, 0.59f, 0.59f, 1.00f);
	colors[ImGuiCol_ButtonActive] = ImVec4(0.78f, 0.78f, 0.78f, 1.00f);
	colors[ImGuiCol_Header] = ImVec4(0.59f, 0.59f, 0.59f, 0.31f);
	colors[ImGuiCol_HeaderHovered] = ImVec4(0.39f, 0.39f, 0.39f, 0.59f);
	colors[ImGuiCol_HeaderActive] = ImVec4(0.39f, 0.39f, 0.39f, 1.00f);
	colors[ImGuiCol_Separator] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
	colors[ImGuiCol_SeparatorHovered] = ImVec4(0.10f, 0.29f, 0.65f, 0.55f);
	colors[ImGuiCol_SeparatorActive] = ImVec4(0.10f, 0.40f, 0.75f, 0.78f);
	colors[ImGuiCol_ResizeGrip] = ImVec4(0.26f, 0.59f, 0.98f, 0.20f);
	colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
	colors[ImGuiCol_ResizeGripActive] = ImVec4(0.26f, 0.59f, 0.98f, 0.95f);
	colors[ImGuiCol_InputTextCursor] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	colors[ImGuiCol_TabHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.43f);
	colors[ImGuiCol_Tab] = ImVec4(0.18f, 0.35f, 1.00f, 0.94f);
	colors[ImGuiCol_TabSelected] = ImVec4(0.20f, 0.41f, 0.68f, 1.00f);
	colors[ImGuiCol_TabSelectedOverline] = ImVec4(0.26f, 0.59f, 0.99f, 1.00f);
	colors[ImGuiCol_TabDimmed] = ImVec4(0.07f, 0.10f, 0.48f, 0.97f);
	colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.00f, 0.07f, 0.00f, 0.23f);
	colors[ImGuiCol_TabDimmedSelectedOverline] = ImVec4(0.50f, 0.50f, 0.50f, 0.00f);
	colors[ImGuiCol_PlotLines] = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
	colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
	colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
	colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
	colors[ImGuiCol_TableHeaderBg] = ImVec4(0.19f, 0.19f, 0.20f, 1.00f);
	colors[ImGuiCol_TableBorderStrong] = ImVec4(0.31f, 0.31f, 0.35f, 1.00f);
	colors[ImGuiCol_TableBorderLight] = ImVec4(0.23f, 0.23f, 0.25f, 1.00f);
	colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
	colors[ImGuiCol_TextLink] = ImVec4(0.00f, 0.15f, 0.43f, 1.00f);
	colors[ImGuiCol_TextSelectedBg] = ImVec4(0.39f, 0.39f, 0.39f, 1.00f);
	colors[ImGuiCol_TreeLines] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
	colors[ImGuiCol_DragDropTarget] = ImVec4(1.00f, 1.00f, 0.00f, 0.90f);
	colors[ImGuiCol_DragDropTargetBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_UnsavedMarker] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	colors[ImGuiCol_NavCursor] = ImVec4(0.09f, 0.47f, 0.03f, 1.00f);
	colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
	colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
	colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.35f);

}

extern int lastMouseX, lastMouseY;
extern std::vector<std::pair<int, bool>>keyDownUp;

void ImGui_ImplBXT_NewFrame(float flTime) {

	auto time = std::chrono::high_resolution_clock::now();

	static auto lastTime = time;

	ImGuiIO& io = ImGui::GetIO();
	io.DeltaTime = std::chrono::duration<float>(time - lastTime).count(); // i guess
	io.MouseDrawCursor = true;
	lastTime = time;

	io.DisplaySize.x = CustomHud::GetScreenInfo().iWidth;
	io.DisplaySize.y = CustomHud::GetScreenInfo().iHeight;

	int mx = 0, my = 0;
	ClientDLL::GetInstance().pEngfuncs->GetMousePosition(&mx, &my);
	io.AddMousePosEvent(mx, my);

	static bool shiftdown = false;
	
	// Input events
	// nd: TODO: This may break platforms / sdl versions / keyboard regions
	while (keyDownUp.size() > 0) {

		auto [keycode, keyDown] = keyDownUp.front();

		keyDownUp.erase(keyDownUp.begin() + 0);

		if (keycode == K_MOUSE1) {
			if (keyDown == true) {
				io.AddMouseButtonEvent(0, true);
			}
			else {
				io.AddMouseButtonEvent(0, false);
			}
		}
		else if (keycode == 239) { // wheeldown
			io.AddMouseWheelEvent(0, -1);
		}
		else if (keycode == 240) { // wheelup
			io.AddMouseWheelEvent(0, 1);
		}
		else if (keycode == 134) { // shift
			io.AddKeyEvent(ImGuiKey_LeftShift, keyDown);
			shiftdown = keyDown;
		}
		else if (keycode == 127) { // BACKSPACE
			io.AddKeyEvent(ImGuiKey_Backspace, keyDown);
		}
		else if(keycode >= 32 && keycode < 127 && keyDown == true) { // ascii

			// TODO: This isn't very nice and assumes NA layout
			static std::map<char, char> shiftModifierLookup = {
				{'`', '~'}, {'1', '!'}, {'2', '@'}, {'3', '#'}, {'4', '$'}, {'5', '%'}, {'6', '^'}, {'7', '&'}, {'8', '*'}, {'9', '('}, {'0', ')'}, {'-', '_'}, {'=', '+'},

				{'[', '{'}, {']', '}'}, {'\\', '|'}, {';', ':'},

				{'\'', '\"'}, {',', '<'}, {'.', '>'}, {'/', '?'}
			};


			if (shiftdown) {
				keycode = toupper(keycode); // Does nothing if keycode is a special char (symbol)

				auto it = shiftModifierLookup.find(keycode);

				if(it != shiftModifierLookup.end()) {
					keycode = it->second;
				}
			}
			
			io.AddInputCharacter((unsigned int)keycode);
		}
	}
}

void ImGui_ImplBXT_RenderDrawData() {
	glEnable(GL_BLEND);
	glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
	ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
}

void ImGui_ImplBXT_Shutdown() {
}
