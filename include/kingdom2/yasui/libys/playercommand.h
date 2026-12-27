#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) PLAYER_COMMAND
		{
			public:
			static inline auto is_disable_item = FindSymbol<bool(*)(char* field_command)>("\x8B\x41\x24\xC1\xE8\x04\xA8\x01", "xxxxxxxx");
		};
	}
}