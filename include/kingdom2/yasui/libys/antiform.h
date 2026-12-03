#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) ANTI_FORM
		{
		    public:
			static inline auto CheckForm = FindSymbol<int(*)(char* player, int form)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x8B\xF2\x48\x8B\xE9\xE8\x00\x00\x00\x00\x85\xC0", "xxxxxxxxxxxxxxxxxxxxxxxxxx????xx");
		};
	}
}