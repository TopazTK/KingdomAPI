#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) AREAINFO
		{
			public:
				static inline auto Get = FindSymbol<char* (*)(int area, int world)>("\x44\x8B\xC1\x85\xC9\x79\x08\x44\x0F\xB6\x05", "xxxxxxxxxxx");
		};
	}
}