#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) COMMAND_MENU
		{
			public:
			static inline auto add = FindSymbol<char* (*)(char* commandMenu, int command, char* target, int amount)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x30\x48\x8B\xD9\x41\x8B\xE9\x8B\xCA\x4D\x8B\xF0\xE8", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto make = FindSymbol<void(*)(char* commandMenu, short* list)>("\x40\x53\x41\x57\x48\x83\xEC\x38\x0F\xB7\x02\x4C\x8B\xFA\x48\x8B\xD9\x85\xC0\x0F\x84", "xxxxxxxxxxxxxxxxxxxxx");
			static inline auto make_by_table = FindSymbol<char* (*)(char* commandMenu, char* table, size_t size, char* target)>("\x48\x8B\xC4\x4C\x89\x48\x20\x48\x89\x50\x10\x53\x41\x54\x41\x57\x48\x83\xEC\x50\x45\x33\xFF\xC7\x41\x10\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto check_cursor = FindSymbol<void (*)(char* commandMenu)>("\x48\x63\x41\x74\x4C\x8B\xC1\x85\xC0\x78", "xxxxxxxxxx");
		};
	}
}