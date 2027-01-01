#pragma once

#include <module_mgr.h>

#include <kingdom2/yasui/libys/ability.h>
#include <kingdom2/naka/libkn/friend_saveram.h>

extern "C"
{
	namespace YS
	{
		struct __declspec(dllexport) PARTRAM
		{
			public:
			short Weapon[0x02];
			char Hp;
			char MaxHp;
			char Mp;
			char MaxMp;
			char Ap;
			char Attack;
			char Wisdom;
			char Defence;
			char MpDrive;
			char MpDriveMax;
			char LevelUpType;
			char Level;
			char ArmorMax;
			char AccessoryMax;
			char ItemMax;
			char Padding;
			short Armor[0x08];
			short Accessory[0x08];
			short Item[0x08];
			short ItemSlot[0x08];
			short ItemSlot[0x08];
			YS::ABILITY::EQUIP Ability[0x50];
			kn::FriendSaveRam friendSaveRam;
		};
	}
}