#pragma once

#include <module_mgr.h>

#include <kingdom2/yasui/libys/episode.h>
#include <kingdom2/yasui/libys/worldflag.h>
#include <kingdom2/yasui/libys/worldstate.h>

extern "C"
{
	namespace dk
	{
		struct __declspec(dllexport) WM_SAVERAM
		{
			public:
			YS::WORLDSTATE WorldState[0x13];
			YS::WORLDFLAG::SAVERAM WorldFlag;
			char CourseState[0x20];
			YS::EPISODE::SAVERAM Episode;
			char WorldLevel;
			char Darkness;
			char Padding[0x02];
		};
	}
}