#pragma once

#include <module_mgr.h>

#include <kingdom2/yasui/libys/ability.h>

extern "C"
{
	namespace YS
	{
		struct __declspec(dllexport) FORMRAM
		{
			public:
			short Weapon;
			char Level;
			char AbilityLevel;
			int Exp;
			YS::ABILITY::EQUIP Ability[0x18];
		};
	}
}