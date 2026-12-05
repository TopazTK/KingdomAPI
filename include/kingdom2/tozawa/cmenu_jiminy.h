#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) Jiminy
		{
			public:
			static inline auto m_MenuPtr = FindSymbol<char**>("\x40\x57\x48\x83\xEC\x40\x48\x89\x5C\x24\x50\x48\x89\x74\x24\x60", "xxxxxxxxxxxxxxxx", 0xE5);
		};
	}
}