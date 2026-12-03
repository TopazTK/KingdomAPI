#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) FADE
		{
			public:
			static inline auto start = FindSymbol<void(*)(char* fade, float from, float to, float time)>("\xF3\x0F\x10\x05\x00\x00\x00\x00\x0F\x2F\xC3\x72\x08\xF3\x0F\x10\x1D", "xxxx????xxxxxxxxx");
		};
	}
}