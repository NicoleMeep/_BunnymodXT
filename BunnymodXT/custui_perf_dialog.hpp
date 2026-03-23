#pragma once

#include <vector>
#include <string>
#include <map>
#include <array>

class PerfDialog {
public:
	PerfDialog();
	void Draw();

	bool bIsOpen;
private:
	std::vector<int>history;
	int perfCount;
	int totalCount;
};