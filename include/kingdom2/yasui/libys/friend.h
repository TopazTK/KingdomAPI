#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) FRIEND
		{
			public:
			static inline auto Friend = FetchRelativePointer<char**>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x30\x4D\x8B\xC8", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x5E);
			static inline auto AppearNearPlayer = FindSymbol<char* (*)(short id, char* orig_pos, float height, float near_range, float far_range)>("\x48\x8B\xC4\x48\x89\x58\x10\x55\x48\x8D\x68\xA9\x48\x81\xEC\xA0\x00\x00\x00\x0F\x29\x70\xE8\x0F\x28\xF2\x0F\x29\x78\xD8\x0F\x28", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
		};
	}
}