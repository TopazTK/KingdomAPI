#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) MUTEX
		{
			public:
			static inline auto is_lock = FindSymbol<bool (*)(char* mutex, int id)>("\x40\x57\x48\x83\xEC\x20\x8B\x41\x24\x48\x8B\xF9\xC1\xE8\x05\xA8", "xxxxxxxxxxxxxxxx", 0x34);
			static inline auto Limit = FindSymbol<char*>("\x40\x57\x48\x83\xEC\x20\x8B\x41\x24\x48\x8B\xF9\xC1\xE8\x05\xA8", "xxxxxxxxxxxxxxxx", 0x43);
			static inline auto CampMenu = FindSymbol<char*>("\x40\x57\x48\x83\xEC\x20\x8B\x41\x24\x48\x8B\xF9\xC1\xE8\x05\xA8", "xxxxxxxxxxxxxxxx", 0x2D);
		};
	}
}