#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) HISTORY
		{
			public:
			static inline auto Enemy = FindSymbol<char*>("\x8B\x0D\x00\x00\x00\x00\x85\xC9\x7E\x25\x48\x8D\x05", "xx????xxxxxxx", 0x2F);
			static inline auto clear = FindSymbol<void(*)(char* history)>("\x48\x89\x7C\x24\x08\x48\x8B\xB9\x20\x08\x00\x00\x33\xC0\xB9\x00", "xxxxxxxxxxxxxxxx");
		};
	}
}