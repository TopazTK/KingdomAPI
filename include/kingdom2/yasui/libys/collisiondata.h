#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) COLLISION_DATA
		{
			public:
			static inline auto next_elem = FindSymbol<char* (*)(char* colldata, int type, char* elem)>("\x4D\x85\xC0\x4D\x8D\x48\x14\x4C\x63\x01\x48\x8D\x41\x40\x49\x0F\x45\xC1\x4F\x8D\x04\x80\x4D\x8D\x40\x10\x4E\x8D\x04\x81\x49\x3B\xC0\x73\x16", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
		};
	}
}