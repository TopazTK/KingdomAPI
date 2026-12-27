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

			static void push(char* motion, int id, float blend_time, float start_time, void(*callback)(char*))
			{
				auto _fetchThing = *(int*)(motion + 0x50);
				*reinterpret_cast<int*>(motion + 0x50) = (_fetchThing + 0x01) % 0x04;

				auto _motionProperties = 0x20 * _fetchThing;

				*reinterpret_cast<float*>(_motionProperties + motion + 0x5C) = blend_time;
				*reinterpret_cast<float*>(_motionProperties + motion + 0x60) = start_time;

				*reinterpret_cast<int*>(_motionProperties + motion + 0x58) = id;
				*reinterpret_cast<char**>(_motionProperties + motion + 0x68) = reinterpret_cast<char*>(callback);
				*reinterpret_cast<int*>(_motionProperties + motion + 0x70) = 0x00;
			}
		};
	}
}