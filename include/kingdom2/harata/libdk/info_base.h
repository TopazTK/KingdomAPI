#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) INFO_BASE
		{
			public:
			static inline auto update = FindSymbol<void(*)(char* base)>("\x48\x8B\xC4\x53\x48\x81\xEC\x80\x00\x00\x00\xF3\x0F\x10\x41\x30", "xxxxxxxxxxxxxxxx");
			static inline auto create = FindSymbol<void(*)(char* base, int priority, int height, int draw_priority, int group, int align)>("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x40\x48\x8B\xF9\x8B\xF2\x48\x83\xC1\x38\xE8\x00\x00\x00\x00\x84\xC0\x00\x00\x39\xB7\xAC\x0D\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxx????xx??xxxxxx", 0x124);

			static inline auto sm_height = FindSymbol<char*>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x48\x89\x7C\x24\x18\x4C\x63\x59\x20", "xxxxxxxxxxxxxxxxxxx", 0x13);
		};
	}
}