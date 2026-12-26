#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) SAVEPOINT
		{
			public:
			static inline auto recover = FindSymbol<void(*)(char* savepoint)>("\x40\x57\x48\x83\xEC\x30\x48\x89\x6C\x24\x48\x48\x8B\xF9\x48\x89\x74\x24\x50\xB9\xFF\xFF\xFF\xFF", "xxxxxxxxxxxxxxxxxxxxxxxx");
		};
	}
}