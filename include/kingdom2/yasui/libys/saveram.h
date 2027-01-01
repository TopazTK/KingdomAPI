#pragma once

#include <module_mgr.h>
#include <kingdom2/yasui/libys/partram.h>
#include <kingdom2/yasui/libys/formram.h>
#include <kingdom2/yasui/libys/minigame.h>
#include <kingdom2/yasui/libys/battlereport.h>

extern "C"
{
	namespace YS
	{
		
		union __declspec(dllexport) SUMMON_ARGS {
			unsigned char IsTinkExist;
			unsigned char GenieForm;
		};

		struct __declspec(dllexport) SAVERAM_BATTLE
		{
			public:
			struct __declspec(dllexport) MICKEY
			{
				short Count;
				short AppearCount;
			};

			YS::PARTRAM PartRam[0x0B];
			YS::FORMRAM FormRam[0x0A];
			char Form;
			char Summon;
			char SummonLevel;
			YS::SUMMON_ARGS SummonArg;
			char Drive;
			char DriveCount;
			char DriveMax;
			char DriveTimeCount;
			float DriveTime;
			float DriveTimeMax;
			char Member[0x4C];
			char Item[0x140];
			char ItemSpecial[0x20];
			int Exp;
			int SummonExp;
			short KnownBattleItem[0x08];
			short ShortcutCommand[0x04];
			char BonusLevel;
			char Padding[0x03];
			char BonusLevelFlag[0x20];
			char BattleLevelFlag[0x20];
			char DisableMpDrive[0x04];
			int KillCountHL[0x60];
			int KillCountNB[0x20];
			short RcCount[0x200];
			short LimitCombo[0x20];
			char BackyardItemFlag[0x28];
			YS::SAVERAM_BATTLE::MICKEY Mickey;
			YS::MINIGAME::SRAM MiniGame;
			char Struggle[0x09];
			YS::BATTLE_REPORT BattleReport;
			short PushWeapon;

			static inline auto inc_kill_count = FindSymbol<void(*)(char* saveram_battle, int part)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x8B\xDA\x48\x8B\xF9\xE8\x00\x00\x00\x00\x84\xC0\x74\x42\x8D\x83\x18\xFC\xFF\xFF", "xxxxxxxxxxxxxxxx????xxxxxxxxxx");
		};
	}
} 