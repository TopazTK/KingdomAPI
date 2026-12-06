#pragma once

#include <module_mgr.h>

extern "C" 
{
	namespace YS
	{
		class __declspec(dllexport) ITEM_PARAM
		{
			public:
			static inline auto Get = FindSymbol<short*(*)(char* itemTable)>("\x0F\xB6\x41\x02\x3C\x02\x72\x1A\x3C\x0D\x76\x0D\x3C\x0F\x77\x12\x0F\xB7\x49\x04\xE9\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxx????");
		};
	}
}