#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk 
	{
		class __declspec(dllexport) TREASURE_INFO 
		{
			public:
			static inline auto openPrizeWindow = FindSymbol<void(*)(const char* message)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\x15\x00\x00\x00\x00\x48\x8B\xD9\x4C\x63\x82\x00\x00\x00\x00", "xxxxxxxxx????xxxxxx????");
		};
	}
}