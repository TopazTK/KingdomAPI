#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) PARTY
		{
			public:
			static inline auto SetWeapon = FindSymbol<void(*)(char* party_ptr, int entry_id, int hand)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x30\x8B\x81\xC8\x06\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto get_partram = FindSymbol<char* (*)(char* party_ptr)>("\x48\x8B\x81\xC0\x05\x00\x00\x8B\x88\x50\x02\x00\x00\xE9", "xxxxxxxxxxxxxx");
		};
	}
}