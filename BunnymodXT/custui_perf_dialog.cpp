#include "stdafx.hpp"

#include "custui_perf_dialog.hpp"

#include "imgui/imgui.h"
#include "modules/ClientDLL.hpp"
#include "modules/HwDLL.hpp"

PerfDialog::PerfDialog() {
	bIsOpen = true;
	perfCount = totalCount = 0;
}

void PerfDialog::Draw() {
	if(!bIsOpen)
		return;

	ImGuiWindowFlags windowFlags =	ImGuiWindowFlags_NoScrollbar |
									ImGuiWindowFlags_NoScrollWithMouse |
									ImGuiWindowFlags_NoTitleBar |
									ImGuiWindowFlags_MenuBar;
}