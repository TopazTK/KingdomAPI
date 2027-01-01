#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace kn
	{
		struct __declspec(dllexport) FriendSaveRam
		{
			public:
			char style;
			char frequencyLevel[0x1F];

			static inline auto item2index = FindSymbol<int(*)(int item_id)>("\x48\x83\xEC\x28\x45\x33\xC0\x48\x8D\x15\x00\x00\x00\x00\x4C\x8D\x0D", "xxxxxxxxxx????xxx");
		};
	}
}