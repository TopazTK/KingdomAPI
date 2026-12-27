#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) BATTLE_REPORT
		{
			public:
			static inline auto IncrementFormCount = FindSymbol<void(*)(int form)>("\x48\x83\xEC\x28\x48\x63\xC1\xBA\xE7\x03\x00\x00", "xxxxxxxxxxxx");
		};
	}
}