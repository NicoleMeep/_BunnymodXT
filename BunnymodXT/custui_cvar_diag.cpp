#include "stdafx.hpp"

#include "custui_cvar_diag.hpp"
#include "cvars.hpp"

#include <algorithm>

#include "imgui/imgui.h"

#include "modules/ClientDLL.hpp"

#include "modules/HwDLL.hpp"

std::vector<std::pair<std::string, std::string>>CVarList;
std::map<std::string, CVarDialog::cvar_value_entry>vals;

struct cvar_diag_user_data {
	std::string cvar_name;
};

CVarDialog::CVarDialog() {
	bDidInit = bDisableDecorations = bIsOpen = false;
}

void CVarDialog::RefreshCVarList() {
	for (auto& cvar : CVars::allCVars) { // Build CVAR list
		auto* ptr = cvar->GetPointer();
		if (ptr == nullptr)
			continue;

		CVarList.push_back(std::make_pair(std::string(ptr->name), std::to_string(ptr->value)));

		std::strcpy(vals[ptr->name].value.data(), ptr->string);
	}

	// Sort by name
	std::sort(CVarList.begin(), CVarList.end(),
		[](auto& a, auto& b) {
			return a.first < b.first;
		}
	);
	bDidInit = true;
}

int callback(ImGuiInputTextCallbackData *data) {

	if (data->EventFlag == ImGuiInputTextFlags_CallbackEdit) {
		cvar_diag_user_data* user_data = static_cast<cvar_diag_user_data*>(data->UserData);
		vals[user_data->cvar_name].bChanged = true;
	}
	return 0;
}

// nd: TODO: this is a hack
int refresh() {
	for (auto& pair : vals) {
		std::string name = pair.first;
		std::array<char, 64> value = pair.second.value;

		std::string str = name + " " + "\"" + value.data() + "\"\n";
		HwDLL::GetInstance().ORIG_Cbuf_InsertText(str.c_str());
	}

	return 0;
}


void CVarDialog::Draw() {
	if (!bIsOpen)
		return;

	if (!bDidInit) {
		RefreshCVarList();
	}

	auto apply = [&](std::string key) {
		auto &entry = vals[key];

		std::string name = key;
		std::array<char, 64> value = entry.value;

		std::string str = name + " " + "\"" + value.data() + "\"\n";
		HwDLL::GetInstance().ORIG_Cbuf_InsertText(str.c_str());

		entry.bChanged = false;
	};

	ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
	if (bDisableDecorations) {
		windowFlags |= ImGuiWindowFlags_NoBackground;
	}

	const ImVec2 DEFAULT_SIZE(300.0f, 512.0f);
	const ImVec2 DEFAULT_POS(CustomHud::GetScreenInfo().iWidth - DEFAULT_SIZE.x, 0);

	ImGui::SetNextWindowSize(DEFAULT_SIZE, ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowPos(DEFAULT_POS, ImGuiCond_FirstUseEver);

	// Test window
	if (ImGui::Begin("bxt_flags", nullptr, windowFlags)) {
		
		static char buf[32] = "";
		ImGui::InputTextWithHint("##asdfnothing", "Filter by name ...", buf, IM_COUNTOF(buf));
		ImGui::SameLine();
		if (ImGui::Button("Apply all")) {
			refresh();
		}

		std::string filter_string(buf);
		for (int i = 0; i < filter_string.length(); i++) {
			filter_string[i] = std::tolower(filter_string[i]);
		}

		ImGui::BeginChild("cvars");
		if (ImGui::BeginTable("split1", 3, ImGuiTableFlags_Resizable | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_Borders | ImGuiTableRowFlags_Headers))
		{
			ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch, 2.0f);
			ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch, 0.5f);
			ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 0.5f);
			ImGui::TableHeadersRow();

			for (auto& cvar : CVarList) {
				if (cvar.first.find(filter_string) == std::string::npos) {
					continue;
				}
				ImGui::TableNextColumn();

				std::string edit_part;
				if (vals[cvar.first].bChanged)
					edit_part = "*";

				ImGui::Text(std::string(cvar.first + edit_part).c_str());
				ImGui::TableNextColumn();

				std::string imguiID = "##" + cvar.first;

				cvar_diag_user_data data;
				data.cvar_name = cvar.first;

				ImGui::InputText(imguiID.c_str(), vals[cvar.first].value.data(), vals[cvar.first].value.size(), ImGuiInputTextFlags_CallbackEdit, callback, &data);

				ImGui::TableNextColumn();
				if (vals[cvar.first].bChanged) {
					std::string text = std::string("Apply") + "##" + cvar.first;
					if (ImGui::Button(text.c_str())) {
						apply(cvar.first);
					}
				}
			}
			ImGui::EndTable();
		}
		ImGui::EndChild();
	}
	ImGui::End();
}