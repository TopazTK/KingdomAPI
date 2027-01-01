#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) Clock
		{
			public:
			struct __declspec(dllexport) SaveRam
			{
				int m_playTime;
				int m_playTimeColor;
				int m_worldPlayTime[0x13];
			};
		};
	}
}