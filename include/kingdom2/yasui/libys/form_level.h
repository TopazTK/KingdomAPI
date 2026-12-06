#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) FORM_LEVEL
		{
			public:
			static inline auto Search = FindSymbol<char* (*)(int form, int level)>("\x48\x83\xEC\x38\x48\x63\xC2\x41\xB9\x08\x00\x00\x00", "xxxxxxxxxxxxx");
			static inline auto CheckWisdomAndFinal = FindSymbol<char* (*)(int part, char* player)>("\x40\x53\x48\x83\xEC\x20\x8B\x82\xE0\x0D\x00\x00\x48\x8B\xDA\x83", "xxxxxxxxxxxxxxxx");
			static inline auto GetSummonTable = reinterpret_cast<char* (*)()>(FindSymbol<char*>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x30\x48\x8B\x15\x00\x00\x00\x00\x48\x8D\x05\x00\x00\x00\x00\x33\xDB\x48", "xxxxxxxxxxxxxxxxxx????xxx????xxx") + 0xC0);
		};
	}
}