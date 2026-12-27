#pragma once

#include <module_mgr.h>

#include <kingdom2/ishi/sequence.h>
#include <kingdom2/harata/libdk/sprite.h>
#include <kingdom2/harata/libdk/info_base.h>
#include <kingdom2/harata/libdk/obj2d.h>
#include <kingdom2/yasui/libys/cachebuff.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) COUNTER
		{
			public:
			static inline auto update = FindSymbol<void(*)(char* counter)>("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x55\x57\x41\x56\x48\x8B\xEC\x48\x83\xEC\x50\x48\x8B\x05", "xxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto forceLeave = FindSymbol<void(*)(char* counter)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x48\x8B\xD9\xE8\x00\x00\x00\x00\x84\xC0\x74\x09\x48\x8B\x03\x48\x8B\xCB\xFF\x50\x20\x48\x8D\x4B\x40\xE8\x00\x00\x00\x00\x84\xC0\x74\x0B\x48\x8B\x43\x40\x48\x8D\x4B\x40\xFF\x50\x20\x48\x81\xC3\x00\x03\x00\x00\xBE\x0D\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx????xxxxxxxxxxxxxxxxxx????xxxxxxxxxxxxxxxxxxxxxxxxxx");
		
			private:

			static void _update(char* counter)
			{
				dk::INFO_BASE::update(counter);

				auto _offsetValue = YI::SEQUENCE::DRAW_OFFSET;
				auto _fetchMission = YS::CACHE_BUFF::SearchByName("msn/us/HB33_FM_LEX.bar", -1) && *reinterpret_cast<int*>(counter + 0x1CB8) == 0x05;

				if (_fetchMission && _offsetValue != 85)
					_offsetValue = 85;

				auto _applyAspect = 0x00;

				auto _fetchActiveX = YI::SEQUENCE::GetActiveX(counter + 0x160);
				auto _fetchNumber = *reinterpret_cast<uint32_t*>(counter + 0x160 + 0x158);

				switch (_fetchNumber)
				{
				case 0x24:
					_applyAspect = _offsetValue * -1;
					break;
				case 0x25:
					_applyAspect = _offsetValue;
					break;
				default:
					_applyAspect = 0x00;
					break;
				}

				*reinterpret_cast<int*>(counter + 0x0028) = _applyAspect + _fetchActiveX;

				if (*reinterpret_cast<uint32_t*>(counter + 0x1CC0) == 0x01)
				{
					if (!dk::Obj2D::isExist(counter + 0x0300))
						dk::COUNTER::forceLeave(counter);
				}

				else
				{
					dk::Sprite::setPos(counter + 0x0300, *reinterpret_cast<int*>(counter + 0x0028), *reinterpret_cast<int*>(counter + 0x002C));

					auto _comboCurrent = **reinterpret_cast<int**>(counter + 0x1C98);
					auto _maxComboCurrent = **reinterpret_cast<int**>(counter + 0x1CA8);
					*reinterpret_cast<int*>(counter + 0x1CA0) = _comboCurrent;
					*reinterpret_cast<int*>(counter + 0x1CB0) = _maxComboCurrent;

					auto _comboDisplay = *reinterpret_cast<int*>(counter + 0x1CA4);
					auto _maxComboDisplay = *reinterpret_cast<int*>(counter + 0x1CB4);

					if (_comboDisplay != _comboCurrent)
					{
						auto _articleCount = *reinterpret_cast<int*>(counter + 0x1CB8);

						char _arrayStringNum[0x06];
						char _arraySequenceNum[0x06];

						memset(_arrayStringNum, 0x00, 0x06);
						memset(_arraySequenceNum, 0x16, 0x06);

						sprintf(_arrayStringNum, "%d", _comboCurrent);

						for (int i = 5; i >= 0; i--)
						{
							if (!_arrayStringNum[i])
								continue;

							for (int z = 5; z >= 0; z--)
							{
								if (_arraySequenceNum[z] == 0x16)
								{
									_arraySequenceNum[z] = (_arrayStringNum[i] - 0x30) + 0x0C;
									break;
								}
							}
						}

						for (int i = 0; i < _articleCount; i++)
						{
							auto _sqdNumber = _arraySequenceNum[5 - i];

							*reinterpret_cast<uint32_t*>(counter + 0x04D4 + 0x01F8 * (i + 2)) = _sqdNumber;
							YI::SEQUENCE::SetNumberForce(counter + 0x0320 + 0x01F8 * (i + 2), _sqdNumber);

							*(counter + 0x04F0 + 0x01F8 * (i + 2)) = 0x00;

							*reinterpret_cast<uint32_t*>(counter + 0x0310 + 0x01F8 * (i + 2)) &= ~0x40;
						}
					}

					if (_maxComboDisplay != _maxComboCurrent)
					{
						auto _articleCount = *reinterpret_cast<int*>(counter + 0x1CB8);

						char _subNumSeqDictionary[0x0A] = { 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21 };

						char _arrayStringSubNum[0x06];
						char _arraySequenceSubNum[0x06];

						memset(_arrayStringSubNum, 0x00, 0x06);
						memset(_arraySequenceSubNum, 0x22, 0x06);

						sprintf(_arrayStringSubNum, "%d", _maxComboCurrent);

						for (int i = 5; i >= 0; i--)
						{
							if (!_arrayStringSubNum[i])
								continue;

							for (int z = 5; z >= 0; z--)
							{
								if (_arraySequenceSubNum[z] == 0x22)
								{
									_arraySequenceSubNum[z] = (_arrayStringSubNum[i] - 0x30) + 0x18;
									break;
								}
							}
						}

						for (int i = 0; i < _articleCount; i++)
						{
							auto _sqdNumber = _arraySequenceSubNum[5 - i];

							*reinterpret_cast<uint32_t*>(counter + 0x04D4 + 0x01F8 * (i + 7)) = _sqdNumber;
							YI::SEQUENCE::SetNumberForce(counter + 0x0320 + 0x01F8 * (i + 7), _sqdNumber);

							*(counter + 0x04F0 + 0x01F8 * (i + 2)) = 0x00;
						}
					}

					*reinterpret_cast<int*>(counter + 0x1CA4) = *reinterpret_cast<int*>(counter + 0x1CA0);
					*reinterpret_cast<int*>(counter + 0x1CB4) = *reinterpret_cast<int*>(counter + 0x1CB0);
				}
			}

			static bool _init()
			{
				ReplaceFunction("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x55\x57\x41\x56\x48\x8B\xEC\x48\x83\xEC\x50\x48\x8B\x05", "xxxxxxxxxxxxxxxxxxxxxxxx", _update);
				return true;
			}

			static inline bool _doInit = _init();
		};
	}
}