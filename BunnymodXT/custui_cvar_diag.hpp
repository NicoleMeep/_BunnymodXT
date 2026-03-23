#pragma once

#include <vector>
#include <string>
#include <map>
#include <array>

// nd: TODO: This is stupid
extern std::vector<std::pair<std::string, std::string>>CVarList;

class CVarDialog {
public:
	CVarDialog();
	void RefreshCVarList();
	void Draw();

	bool bIsOpen;

	struct cvar_value_entry { // nd: TODO: rename
		std::array<char, 64>value;
		bool bChanged;
	};
private:
	bool bDidInit;
	bool bDisableDecorations;
};

extern std::map<std::string, CVarDialog::cvar_value_entry>vals;