#include "hud_custom_draw.hpp"

#include "modules/ClientDLL.hpp"


float CustomHud::consoleColor[3];
int CustomHud::hudColor[3];

int CustomHud::DrawString(int x, int y, const char* s, float r, float g, float b)
{
	ClientDLL::GetInstance().pEngfuncs->pfnDrawSetTextColor(r, g, b);
	return ClientDLL::GetInstance().pEngfuncs->pfnDrawConsoleString(x, y, const_cast<char*>(s));
}

int CustomHud::DrawString(int x, int y, const char* s)
{
	return DrawString(x, y, s, consoleColor[0], consoleColor[1], consoleColor[2]);
}
