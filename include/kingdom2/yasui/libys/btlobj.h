#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) BTLOBJ
		{
			public:
			static inline auto _OVR_add_hp = FindSymbol<void(*)(char* btlobj, int value, int parts, bool is_voice)>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x56\x48\x83\xEC\x20\x48\x8B\xD9\x49\x63\xF0\x48\x8B\x89\xC0\x05\x00\x00\x8B\xEA\x48\x85\xC9\x0F\x84\xDF\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto _OVR__destroy = FindSymbol<void(*)(char* btlobj)>("\x48\x63\x81\xD0\x0D\x00\x00\x48\x8D\x15", "xxxxxxxxxx", 0x16);
		};
	}
}