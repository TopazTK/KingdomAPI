#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) SUMMON_TABLE
		{
			public:
			static inline auto MakeList = FindSymbol<void(*)(char* field_command)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x33\xF6\x48\x8B\xF9\x8B\xDE\x48\x85", "xxxxxxxxxxxxxxxxxxxxxxxx");
		};
	}
}