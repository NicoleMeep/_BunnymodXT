#pragma once

namespace CustomHud
{
	extern float consoleColor[3];
	extern int hudColor[3];

	extern int DrawString(int x, int y, const char* s, float r, float g, float b);
	extern int DrawString(int x, int y, const char* s);
}