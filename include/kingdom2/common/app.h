#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Axa
	{
		class __declspec(dllexport) MyApp
		{
			public:
			static inline auto SystemTask = FindSymbol<char**>("\x48\x83\xEC\x28\x83\x3D\x00\x00\x00\x00\x00\x75\x05\xE8\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xBA\x00\x00\x02\x00\x48\x8D\x0D", "xxxxxx????xxxx????x????xxxxxxxx", 0x28);
		};
	}
}