#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) MOTION
		{
			public:
			static inline auto start = FindSymbol<void(*)(char* motion, int id, float blend_time, float start_time)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x40\x0F\x29\x74\x24\x30\x33\xDB\x0F\x29\x7C\x24\x20\x0F\x28\xF3\x0F\x28\xFA\x48\x89\x59\x50\x8B\xF2\x48\x8B\xF9\x66\x0F\x1F\x44\x00\x00\x48\x85\xDB\x75\x09\x48\x8B\x9F\xD8\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto push = FindSymbol<void(*)(char* motion, int id, float blend_time, float start_time, void(*callback)(char*))>("\x48\x89\x5C\x24\x10\x56\x48\x83\xEC\x30\x44\x0F\xB7\x42\x02\x48", "xxxxxxxxxxxxxxxx", 0x014C);
		};
	}
}