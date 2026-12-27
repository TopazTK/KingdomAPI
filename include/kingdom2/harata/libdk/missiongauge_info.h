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

			private:
			static void _updateGauge(char* missionGauge)
			{
				auto _applyAspect = 0x00;

				auto _factorFloat = *reinterpret_cast<float*>(missionGauge + 0x0CD8);
				auto _fetchParamEx = YI::SEQUENCE::GetParamEx(missionGauge + 0x0908);

				YI::SEQUENCE::SetScaleX(missionGauge + 0x0518, *reinterpret_cast<float*>(missionGauge + 0x0CE8) / _factorFloat);
				YI::SEQUENCE::SetScaleX(missionGauge + 0x0710, 1.0 - *reinterpret_cast<float*>(missionGauge + 0x0CE8) / _factorFloat);

				*reinterpret_cast<int*>(missionGauge + 0x08E8 + 0x01C8) = static_cast<int>((*reinterpret_cast<float*>(missionGauge + 0x0CE8) / _factorFloat) * static_cast<float>(_fetchParamEx));
				*reinterpret_cast<int*>(missionGauge + 0x08E8 + 0x01CC) = 0x00;

				auto _fetchActiveX = YI::SEQUENCE::GetActiveX(missionGauge + 0x160);
				auto _fetchNumber = *reinterpret_cast<uint32_t*>(missionGauge + 0x160 + 0x158);

				switch (_fetchNumber)
				{
				case 0x10:
					_applyAspect = YI::SEQUENCE::DRAW_OFFSET * -1;
					break;
				case 0x11:
					_applyAspect = YI::SEQUENCE::DRAW_OFFSET;
					break;
				default:
					_applyAspect = 0x00;
					break;
				}

				if (YI::SEQUENCE::GetParamSize(missionGauge + 0x160) == -1)
					_applyAspect = _fetchNumber == 0x10 ? -85 : (_fetchNumber == 0x11 ? 85 : 0x00);

				*reinterpret_cast<int*>(missionGauge + 0x0028) = _applyAspect + _fetchActiveX;
			}

			static bool _init()
			{
				ReplaceFunction("\x40\x53\x48\x83\xEC\x30\x48\x8B\xD9\x0F\x29\x74\x24\x20\x48\x81\xC1\x08\x09\x00", "xxxxxxxxxxxxxxxxxxxx", _updateGauge);
				return true;
			}

			static inline bool _doInit = _init();
		};
	}
}