#pragma once

#include <module_mgr.h>

#include <kingdom2/tozawa/menu_util.h>
#include <kingdom2/tozawa/cmenu_top.h>
#include <kingdom2/tozawa/cmenu_comm.h>
#include <kingdom2/tozawa/select.h>
#include <kingdom2/tozawa/sel_hist.h>
#include <kingdom2/ishi/image.h>
#include <kingdom2/ishi/layout.h>
#include <kingdom2/harata/libdk/sprite.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) CmConfig
		{
			static inline char** m_Sel = reinterpret_cast<char**>(moduleStart + 0xBF0150);
			static inline short* s_Info = reinterpret_cast<short*>(moduleStart + 0x5BC340);

			static char* GetSelSeq(int pos, int top)
			{
				auto _fetchListBuff = reinterpret_cast<char*>(Tz::CmTop::GetListBuffer());
				auto _fetchOffset = pos * 0x04;

				if (pos + top != 0x07)
					_fetchOffset += *reinterpret_cast<char*>(*m_Sel + pos + top);

				return _fetchListBuff + 0x220 * _fetchOffset + 0x4360;
			}

			static void Setup()
			{
				Tz::SelHist::Create(0x00, -1, false);

				reinterpret_cast<char*(*)()>(moduleStart + 0x3651A0)();
				Tz::CmConfig::CreateList();

				int _fetchCurPos = Tz::CmTop::GetCurPos(0x24);
				Tz::Select::SetCurrent(*Tz::CmTop::m_MenuPtr, _fetchCurPos, false, -1, -1);

				int _fetchCurTopPos = Tz::CmTop::GetCurTopPos(0x24);
				Tz::Select::SetSelectTop(*Tz::CmTop::m_MenuPtr, _fetchCurTopPos);

				Tz::Select::SetSelectMax(*Tz::CmTop::m_MenuPtr, 0x08);
				Tz::Select::SetPageMode(*Tz::CmTop::m_MenuPtr, false);
				Tz::Select::SetSizeOnPage(*Tz::CmTop::m_MenuPtr, 0x08);

				Tz::Select::SetDisableButton(*Tz::CmTop::m_MenuPtr, 0x10);

				auto _fetchEnable = Tz::Select::GetEnableButton(*Tz::CmTop::m_MenuPtr);
				auto _fetchValue = _fetchEnable | 0xC0000;

				if (Tz::Select::GetSelectPos(*Tz::CmTop::m_MenuPtr) == 0x07)
					_fetchValue = _fetchEnable & 0xFFF3FFFF;

				Tz::Select::SetEnableButton(*Tz::CmTop::m_MenuPtr, _fetchValue);
				Tz::CmConfig::UpdateList();
				Tz::MenuBase::SetSMode(0);
			}

			static void CreateList()
			{
				auto _fetchListBuff = Tz::CmTop::GetListBuffer();

				Tz::MenuUtil::CreateSprt(_fetchListBuff, *Tz::MenuItem::m_pri - 0x02, *Tz::CmTop::m_SeqUnit, *Tz::CmTop::m_ImgUnit, *Tz::CmTop::m_Lay, 0x00E9, 0x00EA, 0x0000, 0x0000);

				for (auto i = 0x00; i < 0x08; i++)
				{
					auto _fetchMain = _fetchListBuff + 0x1060 + (0x220 * i);

					Tz::MenuUtil::CreateMess(_fetchMain, *Tz::MenuItem::m_pri - 0x01, *Tz::CmTop::m_SeqUnit, *Tz::CmTop::m_ImgUnit, *Tz::CmTop::m_Lay, 0x0117, -1, -1, 0, 0);
					Tz::MenuUtil::SetSprtParent(_fetchMain, _fetchListBuff);

					auto _fetchMainCr = YI::SEQUENCE::GetParamCr(_fetchMain + 0x20);

					dk::Sprite::setOffsetPos(_fetchMain, 0, i * _fetchMainCr);

					*reinterpret_cast<int*>(_fetchMain + 0x10) &= ~0x0010;
					*reinterpret_cast<int*>(_fetchMain + 0x10) |= 0x0400;

					*reinterpret_cast<int*>(_fetchMain + 0x214) = 2;

					for (auto z = 0x00; z < 0x04; z++)
					{
						auto _fetchSub = _fetchListBuff + 0x4360 + (0x220 * z) + (0x880 * i);

						Tz::MenuUtil::CreateMess(_fetchSub, *Tz::MenuItem::m_pri - 0x01, *Tz::CmTop::m_SeqUnit, *Tz::CmTop::m_ImgUnit, *Tz::CmTop::m_Lay, i == 0x07 ? 0x102 : *(*m_Sel + i) == z + 0x101, -1, -1, 0, 0);
						Tz::MenuUtil::SetSprtParent(_fetchSub, _fetchListBuff);

						auto _fetchSubCr = YI::SEQUENCE::GetParamCr(_fetchSub + 0x20);
						auto _fetchSubEx = YI::SEQUENCE::GetParamEx(_fetchSub + 0x20);

						dk::Sprite::setNum(_fetchSub, *Tz::CmTop::m_DummySeq);
						dk::Sprite::setOffsetPos(_fetchSub, z * _fetchSubCr, i * _fetchMainCr);

						*reinterpret_cast<int*>(_fetchSub + 0x10) &= ~0x0010;
						*reinterpret_cast<int*>(_fetchSub + 0x10) |= 0x0400;

						*reinterpret_cast<int*>(_fetchSub + 0x204) = 0;
						*reinterpret_cast<int*>(_fetchSub + 0x214) = 2;
						*reinterpret_cast<int*>(_fetchSub + 0x200) = _fetchSubEx;
					}

					auto _fetchSeq = new short[] { *Tz::CmTop::m_DummySeq, * Tz::CmTop::m_DummySeq, * Tz::CmTop::m_DummySeq, * Tz::CmTop::m_DummySeq };
					Tz::Select::SetItem(*Tz::CmTop::m_MenuPtr, i, *Tz::CmTop::m_SeqUnit, *Tz::CmTop::m_ImgUnit, *Tz::CmTop::m_Lay, -1, _fetchSeq, _fetchSeq);

					auto _fetchItemPtr = Tz::Select::GetItemPtr(*Tz::CmTop::m_MenuPtr, i);
					Tz::MenuUtil::SetSprtParent(_fetchItemPtr, Tz::CmConfig::GetSelSeq(i, 0));

					*reinterpret_cast<int*>(_fetchItemPtr + 0x10) &= ~0x0010;
				}
			}

			static void UpdateList()
			{
				auto _fetchListBuff = Tz::CmTop::GetListBuffer();
				auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);

				for (auto i = 0x00; i < 0x08; i++)
				{
					for (auto z = 0x00; z < 0x04; z++)
					{
						auto _fetchSub = _fetchListBuff + 0x4360 + (0x220 * z) + (0x880 * i);

						dk::Sprite::setNum(_fetchSub, *Tz::CmTop::m_DummySeq);
						*reinterpret_cast<int*>(_fetchSub + 0x1F8) = 0;
					}

					auto _fetchLabel = reinterpret_cast<char**>(_fetchListBuff + 0x1258 + (0x220 * i));
					*_fetchLabel = YS::MESSAGE::GetData(s_Info[0x0A * i + 1]);

					auto _fetchCount = s_Info[0x0A * i];

					for (auto z = 0x00; z < _fetchCount; z++)
					{
						auto _fetchButton = _fetchListBuff + 0x4380 + (0x220 * z) + (0x880 * i);

						switch (_fetchCount)
						{
							case 0x01:
								dk::Sprite::setNum(_fetchButton - 0x20, 0x0105);
								break;
							case 0x02:
								dk::Sprite::setNum(_fetchButton - 0x20, 0x00FE + (*(*m_Sel + i) == z));
								break;
							case 0x03:
								dk::Sprite::setNum(_fetchButton - 0x20, 0x0101 + (*(*m_Sel + i) == z));
								break;
							default:
								break;
						}

						auto _fetchParamCr = YI::SEQUENCE::GetParamCr(_fetchButton);
						auto _fetchParamEx = YI::SEQUENCE::GetParamEx(_fetchButton);

						auto _fetchOffsetX = 0x00;
						auto _fetchOffsetY = 0x00;

						dk::Sprite::getOffsetPos(_fetchButton - 0x20, &_fetchOffsetX, &_fetchOffsetY);
						dk::Sprite::setOffsetPos(_fetchButton - 0x20, z * _fetchParamCr, _fetchOffsetY);

						auto _fetchMessageID = s_Info[0x0A * i + 0x02 + z];

						*reinterpret_cast<char**>(_fetchButton + 0x1D8) = YS::MESSAGE::GetData(s_Info[0x0A * i + 0x02 + (i == 0x07 ? *(*m_Sel + 0x07) : z)]);

						*reinterpret_cast<float*>(_fetchButton + 0x1E4) = 0x00;
						*reinterpret_cast<float*>(_fetchButton + 0x1E0) = static_cast<float>(_fetchParamEx);
					}

					auto _fetchItemPtr = Tz::Select::GetItemPtr(*Tz::CmTop::m_MenuPtr, i);
					Tz::MenuUtil::SetSprtParent(_fetchItemPtr, Tz::CmConfig::GetSelSeq(i, _fetchSelectTop));
				}

				Tz::CmConfig::UpdateActive();
			}

			static void UpdateActive()
			{
				auto _fetchListBuff = Tz::CmTop::GetListBuffer();
				auto _fetchSMode = Tz::MenuBase::GetSMode();

				if (Tz::Select::isExist(*Tz::CmTop::m_MenuPtr))
				{
					if (_fetchSMode == 0x01)
					{
						auto _fetchCurrent = Tz::Select::GetCurrent(*Tz::CmTop::m_MenuPtr);
						auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);
						auto _fetchSelSeq = Tz::CmConfig::GetSelSeq(_fetchCurrent, _fetchSelectTop);

						auto _fetchSpriteNum = 0x0000;

						switch (s_Info[10 * (_fetchSelectTop + _fetchCurrent)])
						{
							case 0x01:
								_fetchSpriteNum = 0x0103;
								break;		    
							case 0x02:		   
								_fetchSpriteNum = 0x00FD;
								break;		    
							case 0x03:		    
								_fetchSpriteNum = 0x0100;
								break;
							default:
								break;
						}

						if (dk::Obj2D::isExist(_fetchListBuff + 0x03F0))
						{
							auto _fetchCurrSeq = *reinterpret_cast<char**>(_fetchListBuff + 0x05D0);

							if (_fetchCurrSeq != _fetchSelSeq || Tz::Select::isSelectTopMove(*Tz::CmTop::m_MenuPtr))
							{
								dk::Sprite::setNum(_fetchListBuff + 0x03F0, _fetchSpriteNum);
								dk::Obj2D::commitSuicide(_fetchListBuff + 0x03F0, _fetchSelSeq);

								if (dk::Obj2D::isExist(*Tz::CmTop::m_Light))
								{
									auto _fetchItemPtr = Tz::Select::GetCurrentItemPtr(*Tz::CmTop::m_MenuPtr);

									auto _fetchTopLightPtr = *reinterpret_cast<char**>(Tz::CmTop::m_Light + 0x01E0);
									auto _fetchItemLightPtr = *reinterpret_cast<char**>(_fetchItemPtr + 0x01E0);

									if (_fetchItemLightPtr != _fetchTopLightPtr)
										Tz::LightCur::setParent(*Tz::CmTop::m_Light, _fetchItemLightPtr);
								}
							}
						}

						else
						{
							Tz::MenuUtil::CreateSprt(_fetchListBuff + 0x03F0, *Tz::MenuItem::m_pri + 0x01, *Tz::CmTop::m_SeqUnit, *Tz::CmTop::m_ImgUnit, *Tz::CmTop::m_Lay, _fetchSpriteNum, -1, 0x00, 0x00);
							Tz::MenuUtil::SetSprtParent(_fetchListBuff + 0x03F0, _fetchSelSeq);
						}
					}

					else
					{
						if (dk::Obj2D::isExist(_fetchListBuff + 0x03F0))
						{
							auto _fetchFunction = reinterpret_cast<char**>(_fetchListBuff + 0x03F0) + 0x20;
							reinterpret_cast<void(*)(char*)>(_fetchFunction)(_fetchListBuff + 0x03F0);
						}
					}
				}
			}

			static void SetConfig()
			{
				reinterpret_cast<void(*)()>(moduleStart + 0x365460);
			}

			static void GetConfig()
			{
				
			}

			static void Init()
			{
				if (!*m_Sel)
					*m_Sel = new char[0x40]();
			}

			static void Exit()
			{
				if (*m_Sel)
					delete[] *m_Sel;
			}

			private:
			static bool _init()
			{
				ReplaceFunction("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x30\xE8\x00\x00\x00\x00\x45\x33\xC0\x33\xC9\x41\x8D\x50\xFF\xE8", "xxxxxxxxxxxxxxxx????xxxxxxxxxx", Setup, true);
				ReplaceFunction("\x40\x53\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x58\xE8\xCA\xF3\xF9\xFF\x48\x8B\x0D", "xxxxxxxxxxxxxxxxxxxxxxxxx", UpdateList, true);
				ReplaceFunction("\x48\x89\x5C\x24\x18\x57\x48\x83\xEC\x50\xE8\x00\x00\x00\x00\x48\x8B\xD8", "xxxxxxxxxxx????xxx", UpdateActive, true);
				return true;
			}

			static inline bool _doInit = _init();
		};
	}
}