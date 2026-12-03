#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk 
	{
		class __declspec(dllexport) Scis 
		{
			public:
			static inline auto setScis = FindSymbol<void (*)(char* scissor, short x, short y, short width, short height)>("\x66\x89\x54\x24\x08\x66\xFF\xCA\x66\x44\x89\x44\x24\x0C\x66\x41", "xxxxxxxxxxxxxxxx");
		};
	}
}