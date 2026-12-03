#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) Exp
		{
			public:
			static inline auto getSeqNumber = FindSymbol<int(*)(char* table, int number, int* outtable)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x40\x48\x8B\x05", "xxxxxxxxxxxxxxxxxx");
		};
	}
}