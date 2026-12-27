#pragma once

#include <module_mgr.h>

#include <kingdom2/ishi/sequence.h>
#include <kingdom2/harata/libdk/obj2d.h>
#include <kingdom2/yasui/libys/messagedraw.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) Sprite
		{
			protected:
			static inline auto VIEWPORT_ADDR = FindSymbol<char*>("\x48\x8B\xC4\x57\x41\x56\x41\x57\x48\x81\xEC\x50\x01\x00\x00\x48\xC7\x44\x24\x20\xFE\xFF\xFF\xFF\x48\x89\x58\x10\x48\x89\x68\x18\x48\x89\x70\x20\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\x40\x01\x00\x00\x48\x8B\xE9\x33\xD2\x41\xB8\x00\x01\x00\x00\x48\x8D\x4C\x24\x30\xE8\x00\x00\x00\x00\x45\x33\xFF", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxx", 0x30E);

			public:
			static inline auto VTABLE = FindSymbol<char**>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x20\xE8\x00\x00\x00\x00\x48\x8B", "xxxxxxxxxxxxxxxxxxxxxxxxx????xx", 0x7D);

			static inline auto setNum = FindSymbol<void(*)(char* Sprite, int num)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x89\x91\xD4\x01\x00\x00\x48", "xxxxxxxxxxxxxxxx");
			static inline auto setPos = FindSymbol<void(*)(char* Sprite, int x, int y)>("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x40\x48\x8B\xF9\x8B\xF2\x48\x83\xC1\x38\xE8\x00\x00\x00\x00\x84\xC0\x00\x00\x39\xB7\xAC\x0D\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxx????xx??xxxxxx", 0xBB);
			static inline auto getOffsetPos = FindSymbol<void(*)(char* Sprite, int* xOffset, int* yOffset)>("\x8B\x81\xC8\x01\x00\x00\x89\x02\x8B\x81\xCC\x01\x00\x00\x41\x89", "xxxxxxxxxxxxxxxx");
			static inline auto setOffsetPos = FindSymbol<void(*)(char* Sprite, int xOffset, int yOffset)>("\x89\x91\xC8\x01\x00\x00\x44\x89\x81\xCC\x01\x00\x00\xC3", "xxxxxxxxxxxxxx");
			static inline auto update = FindSymbol<void(*)(char* Sprite)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x8B\x49\x10\x8B\xC1\xC1\xE8", "xxxxxxxxxxxxxxxx");

			static inline auto draw = FindSymbol<void (*)(char* Sprite)>("\x40\x53\x48\x83\xEC\x30\x8B\x41\x10\x48\x8B\xD9\xC1\xE8\x0B\xA8\x01", "xxxxxxxxxxxxxxxxx");
			static inline auto create = FindSymbol<void (*)(char* Sprite, int priority, char* seqd, char* image, int num, int group, int offset16x9)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x20\x4D\x8B\xF0\x49\x8B\xE9", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");

			private:
			static void initWork(char* Sprite)
			{
				memset(Sprite + 0x1C0, 0x00, 0x10);

				*reinterpret_cast<float*>(Sprite + 0x1D0) = 1.0;

				*reinterpret_cast<char**>(Sprite + 0x1C0) = nullptr;
				*reinterpret_cast<char**>(Sprite + 0x1C8) = 0x00;

				*reinterpret_cast<char**>(Sprite + 0x1E0) = nullptr;
				*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;

				if (*reinterpret_cast<char**>(Sprite + 0x1E0))
				{
					*reinterpret_cast<char**>(Sprite + 0x1E8) = nullptr;
					*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;

					while (*reinterpret_cast<char**>(Sprite + 0x1E8))
					{
						*reinterpret_cast<char**>(Sprite + 0x1E0) = nullptr;
						*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;

						if (!*reinterpret_cast<char**>(Sprite + 0x1E0))
							break;

						*reinterpret_cast<char**>(Sprite + 0x1E8) = nullptr;
						*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;
					}
				}

				*reinterpret_cast<char**>(Sprite + 0x1E8) = nullptr;
				*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;

				if (*reinterpret_cast<char**>(Sprite + 0x1E8))
				{
					*reinterpret_cast<char**>(Sprite + 0x1E0) = nullptr;
					*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;

					if (*reinterpret_cast<char**>(Sprite + 0x1E0))
					{
						*reinterpret_cast<char**>(Sprite + 0x1E8) = nullptr;
						*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;

						while (*reinterpret_cast<char**>(Sprite + 0x1E8))
						{
							*reinterpret_cast<char**>(Sprite + 0x1E0) = nullptr;
							*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;

							if (!*reinterpret_cast<char**>(Sprite + 0x1E0))
								break;

							*reinterpret_cast<char**>(Sprite + 0x1E8) = nullptr;
							*reinterpret_cast<uint32_t*>(Sprite + 0x010) |= 0x0800;
						}
					}
				}

				Sprite[0x1F1] = 0x00;
			}

			static void _draw(char* Sprite)
			{
				if (!YI::SEQUENCE::CAN_DRAW && !MENU::isRunning())
					return;

				int _activeX = 0;
				int _activeY = 0;

				auto _fetchObject = *reinterpret_cast<char**>(Sprite + 0x01E0);
				auto _fetchSequence = *reinterpret_cast<char**>(Sprite + 0x01E8);

				auto _didObjectInit = *reinterpret_cast<int*>(Sprite + 0x0010) & 0x0800;
				auto _canObjectDraw = *reinterpret_cast<int*>(Sprite + 0x0010) & 0x1000;

				if (_didObjectInit != 0x0000)
				{
					if (_fetchObject)
						if (!dk::Obj2D::isExist(_fetchObject))
							return;

					if (_fetchSequence)
					{
						auto _canSequenceDraw = *reinterpret_cast<int*>(_fetchSequence + 0x0140) != 0x00;

						if (!_canSequenceDraw)
							return;
					}
				}

				if (_fetchObject)
				{
					_activeX = YI::SEQUENCE::GetActiveX(_fetchObject + 0x0020) + *reinterpret_cast<int*>(_fetchObject + 0x01C8) + *reinterpret_cast<int*>(_fetchObject + 0x01C0);
					_activeY = YI::SEQUENCE::GetActiveY(_fetchObject + 0x0020) + *reinterpret_cast<int*>(_fetchObject + 0x01CC) + *reinterpret_cast<int*>(_fetchObject + 0x01C4);

					*reinterpret_cast<int*>(Sprite + 0x01C0) = _activeX;
					*reinterpret_cast<int*>(Sprite + 0x01C4) = _activeY;
				}

				if (_fetchSequence)
				{
					_activeX = YI::SEQUENCE::GetActiveX(_fetchSequence) + *reinterpret_cast<int*>(_fetchSequence + 0x018C);
					_activeY = YI::SEQUENCE::GetActiveY(_fetchSequence) + *reinterpret_cast<int*>(_fetchSequence + 0x0190);

					*reinterpret_cast<int*>(Sprite + 0x01C0) = _activeX;
					*reinterpret_cast<int*>(Sprite + 0x01C4) = _activeY;
				}

				if ((_fetchObject || _fetchSequence) && (*reinterpret_cast<int*>(Sprite + 0x0010) & 0x0200) != 0x0000)
				{
					auto _activeRGBA = YI::SEQUENCE::GetActiveRGBA(_fetchObject ? _fetchObject + 0x0020 : _fetchSequence);

					auto _factorA = static_cast<float>((_activeRGBA & 0xFF000000) >> 0x18) * 0.0078125;

					auto _factorR = *reinterpret_cast<float*>(Sprite + 0x017C);
					auto _factorG = *reinterpret_cast<float*>(Sprite + 0x0180);
					auto _factorB = *reinterpret_cast<float*>(Sprite + 0x0184);

					if ((*reinterpret_cast<int*>(Sprite + 0x0010) & 0x0400) == 0x0000)
					{
						_factorB = ((_activeRGBA & 0x00FF0000) >> 0x10) * 0.0078125;
						_factorG = ((_activeRGBA & 0x0000FF00) >> 0x08) * 0.0078125;
						_factorR = (_activeRGBA & 0x000000FF) * 0.0078125;
					}

					YI::SEQUENCE::SetColorRate(Sprite + 0x0020, _factorR, _factorG, _factorB, _factorA);
				}

				if (_canObjectDraw == 0x0000)
				{
					auto _fetchAspect = *reinterpret_cast<int*>(Sprite + 0x1DC);
					auto _applyAspect = _fetchAspect == 0x00 ? 0x00 : (_fetchAspect > 0x00 ? YI::SEQUENCE::DRAW_OFFSET : YI::SEQUENCE::DRAW_OFFSET * -1);

					auto _objectStart = Sprite + 0x0020;

					auto _fetchCurrentX = *reinterpret_cast<int*>(Sprite + 0x01C8) + *reinterpret_cast<int*>(Sprite + 0x01C0);
					auto _fetchCurrentY = *reinterpret_cast<int*>(Sprite + 0x01CC) + *reinterpret_cast<int*>(Sprite + 0x01C4);

					*reinterpret_cast<int*>(_objectStart + 0x018C) = _fetchCurrentX + _applyAspect;
					*reinterpret_cast<int*>(_objectStart + 0x0190) = _fetchCurrentY;

					YI::SEQUENCE::Draw(_objectStart);
				}

			}

			static void _create(char* Sprite, int priority, char* seqd, char* image, int num, int group, int offset16x9)
			{
				dk::Obj2D::create(Sprite, priority, group);
				dk::Sprite::initWork(Sprite);

				if (seqd && image)
				{
					YI::SEQUENCE::Init(Sprite + 0x20, seqd, image);

					*reinterpret_cast<int*>(Sprite + 0x1D4) = num;
					YI::SEQUENCE::SetNumberForce(Sprite + 0x20, num);

					Sprite[0x1F0] = 0x00;
					*reinterpret_cast<int*>(Sprite + 0x1DC) = offset16x9;
					*reinterpret_cast<int*>(Sprite + 0x1D8) = UINT32_MAX;
				}
			}

			static bool _init()
			{
				ReplaceFunction("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x20\x4D\x8B\xF0\x49\x8B\xE9", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx", _create);
				ReplaceFunction("\x40\x53\x48\x83\xEC\x30\x8B\x41\x10\x48\x8B\xD9\xC1\xE8\x0B\xA8\x01", "xxxxxxxxxxxxxxxxx", _draw);
				return true;
			}

			static inline bool _doInit = _init();
		};

		class __declspec(dllexport) SpriteMessage
        {
			public:
			static inline auto VTABLE = FindSymbol<char**>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x20\xBF\x05\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x2F);
			static inline auto Constructor = FindSymbol<void(*)(char* spriteMessage)>("\x48\x89\x5C\x24\x20\x55\x57\x41\x57\x48\x83\xEC\x20\x48\x8B\x05", "xxxxxxxxxxxxxxxx", 0x11C);
			static inline auto Dispose = FindSymbol<void(*)(char* spriteMessage)>("\x40\x57\x41\x56\x48\x83\xEC\x28\x44\x8B\xF2\x48\x8B\xF9\xF6\xC2", "xxxxxxxxxxxxxxxx", 0xA3);
			static inline auto drawMessage = FindSymbol<int(*)(char* spriteMessage)>("\x40\x56\x48\x81\xEC\xF0\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\xD0\x00\x00\x00\x48\x8B\xF1\x48\x8B\x89", "xxxxxxxxxxxx????xxxxxxxxxxxxxxxxx");
        
			private:
			static int _drawMessage(char* Sprite)
			{
				if (!YI::SEQUENCE::CAN_DRAW && !MENU::isRunning())
					return NULL;

				char _messageDrawInst[0x100];

				int _activeX = 0;
				int _activeY = 0;

				auto _fetchObject = *reinterpret_cast<char**>(Sprite + 0x01E0);
				auto _fetchSequence = *reinterpret_cast<char**>(Sprite + 0x01E8);
				auto _fetchMessage = *reinterpret_cast<char**>(Sprite + 0x01F8);

				auto _didObjectInit = *reinterpret_cast<int*>(Sprite + 0x0010) & 0x0800;
				auto _canObjectDraw = *reinterpret_cast<int*>(Sprite + 0x0010) & 0x1000;
				auto _hasParamXY = *reinterpret_cast<int*>(Sprite + 0x0010) & 0x0010;

				auto _isColored = *reinterpret_cast<int*>(Sprite + 0x0010) & 0x0004;
				auto _isColorSpecial = *reinterpret_cast<int*>(Sprite + 0x0010) & 0x0008;

				if (_didObjectInit != 0x0000)
				{
					if (_fetchObject)
						if (!dk::Obj2D::isExist(_fetchObject))
							return NULL;

					if (_fetchSequence)
					{
						auto _canSequenceDraw = *reinterpret_cast<int*>(_fetchSequence + 0x0140) - 1 <= 0x01;

						if (!_canSequenceDraw)
							return NULL;
					}
				}

				_activeX = YI::SEQUENCE::GetActiveX(Sprite + 0x0020) + *reinterpret_cast<int*>(Sprite + 0x01C8);
				_activeY = YI::SEQUENCE::GetActiveY(Sprite + 0x0020) + *reinterpret_cast<int*>(Sprite + 0x01CC);

				if (_hasParamXY != 0x0000)
				{
					_activeX += YI::SEQUENCE::GetParamX(Sprite + 0x0020);
					_activeY += YI::SEQUENCE::GetParamY(Sprite + 0x0020);
				}

				unsigned int _activeRGBA = *reinterpret_cast<int*>(Sprite + 0x0208);

				if (_isColored != 0x0000)
				{
					auto _fetchRGBA = YI::SEQUENCE::GetActiveRGBA(Sprite + 0x0020);

					if (_isColorSpecial != 0x0000)
						_fetchRGBA ^= (_activeRGBA ^ _fetchRGBA) & 0xFFFFFF;

					auto _valueA = static_cast<int>(((_fetchRGBA & 0xFF000000) >> 0x18) * *reinterpret_cast<float*>(Sprite + 0x0188));
					auto _valueB = static_cast<int>(((_fetchRGBA & 0x00FF0000) >> 0x10) * *reinterpret_cast<float*>(Sprite + 0x017C));
					auto _valueG = static_cast<int>(((_fetchRGBA & 0x0000FF00) >> 0x08) * *reinterpret_cast<float*>(Sprite + 0x0180));
					auto _valueR = static_cast<int>((_fetchRGBA & 0x000000FF) * *reinterpret_cast<float*>(Sprite + 0x0184));

					_valueA = _valueA > 0xFF ? 0xFF : _valueA;
					_valueR = _valueR > 0xFF ? 0xFF : _valueR;
					_valueG = _valueG > 0xFF ? 0xFF : _valueG;
					_valueB = _valueB > 0xFF ? 0xFF : _valueB;

					_activeRGBA = _valueR | ((_valueG | ((_valueB | (_valueA << 8)) << 8)) << 8);
				}

				if (_fetchMessage)
				{
					auto _fetchAspect = *reinterpret_cast<int*>(Sprite + 0x0218);
					auto _applyAspect = _fetchAspect == 0x00 ? 0x00 : (_fetchAspect > 0x00 ? YI::SEQUENCE::DRAW_OFFSET : YI::SEQUENCE::DRAW_OFFSET * -1);

					auto _objectStart = Sprite + 0x0020;

					auto _fetchCurrentX = _activeX + *reinterpret_cast<int*>(Sprite + 0x01C0) + static_cast<int>(*reinterpret_cast<float*>(Sprite + 0x0200));
					auto _fetchCurrentY = _activeY + *reinterpret_cast<int*>(Sprite + 0x01C4) + static_cast<int>(*reinterpret_cast<float*>(Sprite + 0x0204));

					YS::MESSAGEDRAW::Constructor(_messageDrawInst, *reinterpret_cast<int*>(Sprite + 0x0210), _fetchMessage, *reinterpret_cast<int*>(Sprite + 0x020C), *reinterpret_cast<int*>(Sprite + 0x0214));
					YS::MESSAGEDRAW::set_line_space(_messageDrawInst, YI::SEQUENCE::GetParamCr(Sprite + 0x0020));
					YS::MESSAGEDRAW::draw(_messageDrawInst, _fetchCurrentX + _applyAspect, _fetchCurrentY, _activeRGBA);
				}

				return _activeRGBA;
			}

			static bool _init()
			{
				ReplaceFunction("\x40\x56\x48\x81\xEC\xF0\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\xD0\x00\x00\x00\x48\x8B\xF1\x48\x8B\x89", "xxxxxxxxxxxx????xxxxxxxxxxxxxxxxx", _drawMessage);
				return true;
			}

			static inline bool _doInit = _init();
		};
	}
}