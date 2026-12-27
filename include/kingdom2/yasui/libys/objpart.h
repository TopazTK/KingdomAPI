#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) OBJPART
		{
			public:
			static inline auto GetTargetCommand = FindSymbol<short(*)(int part_num)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x48\x8B\xE9\x48\x81\xC1\x28\x02\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x6C);
			static inline auto GetChangeinCommand = FindSymbol<short(*)(int part_num)>("\x40\x57\x48\x83\xEC\x40\x48\x8B\x91\xD8\x0B\x00\x00", "xxxxxxxxxxxxx", 0x159);
		};
	}
}