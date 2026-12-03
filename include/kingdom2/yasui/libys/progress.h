#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) PROGRESS
		{
			public:
			static inline auto CheckFlag = FindSymbol<bool(*)(int progress)>("\x44\x8B\xC1\x81\xF9\xFF\xFF\x00\x00\x75\x03", "xxxxxxxxxxx");
			static inline auto SetFlag = FindSymbol<void(*)(int progress)>("\x41\x56\x48\x83\xEC\x40\x48\x89\x5C\x24\x50\x44\x8B\xF1\x48\x89", "xxxxxxxxxxxxxxxx");
		};
	}
}
