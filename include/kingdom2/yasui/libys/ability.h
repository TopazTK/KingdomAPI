#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) ABILITY
		{
			public:
			struct __declspec(dllexport) EQUIP
			{
				unsigned short IsEquip : 0x01;
				unsigned short Item : 0x0F;
			};
		};
	}
}