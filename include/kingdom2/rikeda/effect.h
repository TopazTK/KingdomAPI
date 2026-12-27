#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace ryj
	{
		class __declspec(dllexport) EFFECT
		{
			public:
			static inline auto kill = FindSymbol<void (*)(char* effect)>("\x40\x53\x48\x83\xEC\x20\x81\x49\x0C\x01\x00\x01\x00\x48\x8B\xD9", "xxxxxxxxxxxxxxxx");
		};
	}
}