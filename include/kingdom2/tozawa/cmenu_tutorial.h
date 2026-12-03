#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) CmTutorial
		{
			public:
			static inline auto Setup = FindSymbol<void(*)(int type, int mode)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x20\x8B\xF1\x8B\xDA\xB1\x01", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
		};
	}
}