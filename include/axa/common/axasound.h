#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Axa
	{
		class __declspec(dllexport) AxaSoundManager
		{
			public:
			static inline auto StreamCount = FindSymbol<char*>("\x40\x56\x57\x41\x56\x48\x83\xEC\x40\x48\xC7\x44\x24\x30\xFE\xFF\xFF\xFF\x48\x89\x5C\x24\x60", "xxxxxxxxxxxxxxxxxxxxxxx", 0x16F);
		};
	}
}