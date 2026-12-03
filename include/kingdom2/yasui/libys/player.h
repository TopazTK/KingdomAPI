#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) PLAYER
		{
			public:
			static inline auto Player = FetchRelativePointer<char**>("48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x81\xEC\xD0\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x3B);
		};
	}
}