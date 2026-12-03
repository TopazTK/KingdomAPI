#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) WEAPON
		{
			public:
			static inline auto Init = FetchFunctionFromCall<char*(*)(char* addr, char* objentry, char* partyObject, int part, int hand, int priority)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x1FC);
		};

		class __declspec(dllexport) WEAPON_ENTRY
		{
			public:
			static inline auto Get = FetchFunctionFromCall<short(*)(int part, short item)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x152);

		};

		class __declspec(dllexport) WEAPON_MSET
		{ 
			public:
			static inline auto GetFilename = FindSymbol<char*(*)(int part, int hand, char* buff)>("\x48\x83\xEC\x28\x48\x63\xC2\x4C\x63\xC9\x4A\x8D\x14\x48\x48\xC1", "xxxxxxxxxxxxxxxx");
		};
	}
}