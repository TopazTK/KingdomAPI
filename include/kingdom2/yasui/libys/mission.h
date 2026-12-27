#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{ 
		class __declspec(dllexport) MISSION
		{
			public:
			static inline auto GetAntiRate = FindSymbol<int(*)()>("\x48\x8B\x05\x00\x00\x00\x00\x48\x85\xC0\x74\x09\x48\x8B\x40\x08\x0F\xB6\x40\x0E\xC3\xB8\x01\x00\x00\x00", "xxx????xxxxxxxxxxxxxxxxxxx");
			static inline auto IsDisableKH1Form = FindSymbol<bool(*)()>("\x40\x57\x48\x83\xEC\x20\x8B\x41\x24\x48\x8B\xF9\xC1\xE8\x05\xA8", "xxxxxxxxxxxxxxxx", 0x75);

			static inline auto SetPause = FindSymbol<void(*)(int)>("\x48\x8B\x05\x00\x00\x00\x00\x48\x85\xC0\x74\x06\x09\x88\xA0\x06\x00\x00\xC3", "xxx????xxxxxxxxxxxx");
			static inline auto ResetPause = FindSymbol<void(*)(int)>("\x48\x8B\x05\x00\x00\x00\x00\x48\x85\xC0\x74\x08\xF7\xD1\x21\x88\xA0\x06\x00\x00\xC3", "xxx????xxxxxxxxxxxxxx");
		};
	}
}
