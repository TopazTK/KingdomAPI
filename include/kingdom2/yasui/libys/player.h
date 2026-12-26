#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) PLAYER
		{
			public:
			static inline auto _OVR_exec_command_player = FindSymbol<void(*)(char* player, char* command)>("\x48\x89\x5C\x24\x10\x57\x48\x83\xEC\x30\x81\xA1\x24\x01\x00\x00", "xxxxxxxxxxxxxxxx");
			static inline auto is_changing = FindSymbol<bool(*)(char* player)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x192);
			static inline auto Player = FindSymbol<char**>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x81\xEC\xD0\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x38);
		};
	}
}