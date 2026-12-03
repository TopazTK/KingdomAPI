#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) MISSION_COUNT
		{
			public:
				static inline void(*destroy)(char* missionCount);
		};
	}
}