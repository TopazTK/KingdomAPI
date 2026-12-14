#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) PartyInfo
		{
			public:
			static inline auto GetSheet = FindSymbol<char* (*)(char* partyInfo, int num)>("\x48\x63\xC2\x48\xFF\xC0\x48\xC1\xE0\x05\x48\x8B\x04\x08\xC3", "xxxxxxxxxxxxxxx");
			static inline auto GetName = FindSymbol<char* (*)(char* partyInfo, int num)>("\x48\x63\xC2\x48\xC1\xE0\x05\x48\x8B\x44\x08\x10\xC3", "xxxxxxxxxxxxx");
			static inline auto GetPartNum = FindSymbol<int(*)(char* partyInfo, int num)>("\x85\xD2\x78\x11\x3B\x11\x7D\x0D\x48\x63\xC2\x48\xC1\xE0\x05\x0F", "xxxxxxxxxxxxxxxx");
			static inline auto Party2Idx = FindSymbol<int(*)(char* partyInfo, int party)>("\x4C\x63\x19\x33\xC0\x45\x85\xDB", "xxxxxxxx");
		};
	}
}