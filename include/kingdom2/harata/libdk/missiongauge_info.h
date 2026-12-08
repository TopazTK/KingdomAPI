#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk 
	{
		class __declspec(dllexport) MISSION_GAUGE
		{
			public:
			static inline auto create = FindSymbol<void(*)(char* missionGauge, char* imd, char* sqd, int align, float gaugeMax, int* gaugeNow, int pri)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x48\x8B\x84\x24", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto updateGauge = FindSymbol<void(*)(char* missionGauge)>("\x40\x53\x48\x83\xEC\x30\x48\x8B\xD9\x0F\x29\x74\x24\x20\x48\x81\xC1\x08\x09\x00", "xxxxxxxxxxxxxxxxxxxx");
		};
	}
}