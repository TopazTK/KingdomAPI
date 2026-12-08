#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk
	{
		class  __declspec(dllexport) RADAR
		{
			public:
			static inline auto s_radar = FindSymbol<char**>("\x48\x89\x5C\x24\x18\x48\x89\x6C\x24\x20\x56\x57\x41\x54\x48\x83", "xxxxxxxxxxxxxxxx", 0xD1);
		};
	}
}