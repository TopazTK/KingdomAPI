#pragma once 

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) Layout
		{
			public:
			static inline auto VTABLE_LAYOUT = FindSymbol<char**>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xD9\x48\x8D\x05\x00\x00\x00\x00\x48\x89\x01\x33\xC9", "xxxxxxxxxxxxxxxx????xxxxx", 0x49);

			static inline auto create = FindSymbol<void(*)(char* layout, int pri, char* lad, char* imz, int num, int group)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x49\x8B\xF0\x49\x8B\xF9", "xxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto SetImageCache = FindSymbol<void(*)(char* layout)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x8B\x71\x40\x33\xDB\x48\x8B\xF9\x85", "xxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto Alloc = FindSymbol<char*(*)(int size)>("\x40\x57\x48\x83\xEC\x40\xB9\xF8\x00\x00\x00\xE8", "xxxxxxxxxxxx", 0x0B);
			static inline auto setNextNum = FindSymbol<void(*)(char* layout, int num)>("\x48\x83\xEC\x28\xE8\x00\x00\x00\x00\x8B\x15\x00\x00\x00\x00\x48\x8B\xC8\xE8\x00\x00\x00\x00", "xxxxx????xx????xxxx????", 0x81);
		};
	}
}