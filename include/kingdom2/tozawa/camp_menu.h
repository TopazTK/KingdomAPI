#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) CampMenu
		{
			public:
				static inline auto Start = FindSymbol<void(*)(int type, long param)>("\x40\x56\x41\x56\x41\x57\x48\x83\xEC\x20\x45\x32\xFF\x44\x8B\xF2\x44\x38\x3D\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxx????");
		};
	}
}
