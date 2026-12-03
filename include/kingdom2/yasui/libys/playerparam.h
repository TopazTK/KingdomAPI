#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) PLAYERPARAM
		{
			public:
			static inline auto Apply = FindSymbol<void (*)(int param)>("\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x20\x4C\x8B\x0D", "xxxxxxxxxxxxxx");
		};
	}
}
