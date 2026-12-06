#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) BGM
		{
			public:
			static inline auto status = FindSymbol<char*>("\x40\x53\x48\x83\xEC\x30\x0F\xB6\x05", "xxxxxxxxx", 0x65);
		};
	}
}
