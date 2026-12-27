#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) CHANGEFORM
		{
			public:
			static inline auto Start = FindSymbol<void(*)(char* player, int form)>("\x48\x89\x5C\x24\x10\x57\x48\x83\xEC\x20\x8B\xFA\x48\x8B\xD9\xE8", "xxxxxxxxxxxxxxxx");
		};
	}
}