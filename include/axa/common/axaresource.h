#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Axa
	{
		class __declspec(dllexport) ResourceEntry
		{
			public:
			static inline auto ReadDataLocal = FindSymbol<char* (*)(char* resourceEntry, char* base, const char* folder, const char* file)>("\x4C\x8B\x91\x70\x06\x00\x00\x4D\x8B\xD9\x4D\x85\xD2", "xxxxxxxxxxxxx");
		};
	}
}