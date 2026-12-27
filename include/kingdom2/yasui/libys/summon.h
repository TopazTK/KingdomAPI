#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) SUMMON
		{
			public:
			static inline auto Start = FindSymbol<void(*)(char* player, short elem)>("\x40\x53\x55\x41\x56\x48\x83\xEC\x50\x48\x8B\x05", "xxxxxxxxxxxx");
			static inline auto End = FindSymbol<void(*)()>("\x48\x83\xEC\x48\x83\x3D\x00\x00\x00\x00\x00\x74\x51", "xxxxxx????xxx");
			static inline auto GetMode = FindSymbol<int(*)()>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\xE8\x00\x00\x00\x00\x33\xD2\xC7\x43\x04\x40\x49\x4E\x54\x85\xC0\x0F\x95\xC2\x89\x13\x48\x83\xC4\x20\x5B\xC3", "xxxxxxxxxx????xxxxxxxxxxxxxxxxxxxxxx", 0x09);
			static inline auto MakeGenieFormList = FindSymbol<int(*)(char* out_array)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x48\x8B\xF9\x33\xF6\xBB\x01\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
		};
	}
}