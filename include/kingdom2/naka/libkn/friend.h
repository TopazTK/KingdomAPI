#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace kn
	{
		class __declspec(dllexport) Friend
		{
			public:
			static inline auto equippedAbility = FindSymbol<bool(*)(char* obj, int abilityID, int abilityItemID)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x41\x8B\xF8\x48\x8B\xD9\x45\x85\xC0\x79\x09\x8B\xCA\xE8", "xxxxxxxxxxxxxxxxxxxxxxxx");
		};
	}
}