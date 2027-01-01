#pragma once

#include <module_mgr.h>

#include <kingdom2/common/area.h>
#include <kingdom2/harata/libdk/clock.h>
#include <kingdom2/harata/libdk/wm_saveram.h>
#include <kingdom2/tozawa/menu_sram.h>
#include <kingdom2/sugi/editsave.h>
#include <kingdom2/rikeda/saveram_gumibattle.h>
#include <kingdom2/yasui/libys/saveram.h>

extern "C"
{
	struct __declspec(dllexport) SAVERAM
	{
		public:
		struct __declspec(dllexport) HEADER
		{
			int ID;
			int Version;
			int CheckSum;
		};

		struct __declspec(dllexport) SYSTEM
		{
			char World;
			char Area;
			char Entrance;
			char endian;
			AREA::SET Set[0x4C0];
			char ProgressFlag[0x260];
			char WorldPoint[0x08];
			short DisArea[0x400];
			char VisitArea[0x98];
			char MenuFlag[0x1C];
			char TreasureFlag[0x40];
			char BgmSet[0x13];
			char SaveFlag[0x40];
			int Munnies;
			dk::Clock::SaveRam PlayTime;
			int GameLevel;
			char Flag[0x04];
			char Jigsaw[0x50];
		};

		SAVERAM::HEADER Header;
		SAVERAM::SYSTEM System;
		YS::SAVERAM_BATTLE Battle;
		dk::WM_SAVERAM WorldMap;
		Tz::MenuSRam Menu;
		Ts::EDITSAVE GumiEdit;
		ryj::SAVERAM_GUMIBATTLE GumiBattle;

		static inline auto SaveRam = FindSymbol<SAVERAM*>("\x48\x89\x5C\x24\x10\x56\x44\x0F\xB6\x11\x4C\x8B\xC1\x44\x88\x15\x00\x00\x00\x00\x41\x8B\xD2\x44\x0F\xB6\x59\x01\xBE\xFF\xFF\x00\x00\x48\xC1\xE2\x06\x49\x03\xD3\x44\x88\x1D\x00\x00\x00\x00", "xxxxxxxxxxxxxxxx????xxxxxxxxxxxxxxxxxxxxxxx????", 0x3D);
	};
}