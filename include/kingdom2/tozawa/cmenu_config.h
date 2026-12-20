#pragma once

#include <module_mgr.h>

#include <kingdom2/tozawa/menu_util.h>
#include <kingdom2/tozawa/cmenu_top.h>
#include <kingdom2/tozawa/cmenu_comm.h>
#include <kingdom2/tozawa/cmenu_help.h>
#include <kingdom2/tozawa/scroll_bar.h>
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
		public:
			struct Entry
			{
				bool IsVisible;
				int Count;
				short TitleID;
				short SelectorIDs[0x04];
				short HelpMessageIDs[0x04];
				int Toggles[0x04];
				Entry* Child;
				int ChildSelect;
			};

			static inline deque<Entry> Children = deque<Entry>
			{
				Entry{ true, 0x02, 0x3717, { 0x371E, 0x371F },					{ 0x3720, 0x3721 },					{ 0x0000, 0x0010 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3718, { 0x3722, 0x3723 },					{ 0x3724, 0x3725 },					{ 0x0000, 0x0020 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x42F5, { 0x42F8, 0x42F9 },					{ 0x42FA, 0x42FB },					{ 0x0000, 0x0100 },	 				nullptr, 0x0000 },
				Entry{ true, 0x02, 0x42F6, { 0x42FC, 0x42FD },					{ 0x42FE, 0x42FF },					{ 0x0000, 0x0080 },					nullptr, 0x0000 },
				Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
				Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
				Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
								Entry{ true, 0x03, 0x42F7, { 0x4302, 0x4300, 0x4301 },			{ 0x4305, 0x4303, 0x4304 },			{ 0x0200, 0x0400, 0x0000 },			nullptr, 0x0000 },
				Entry{ true, 0x02, 0x3719, { 0x3726, 0x3727 },					{ 0x3728, 0x3729 },					{ 0x0008, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371A, { 0x372A, 0x3752 },					{ 0x372C, 0x372D },					{ 0x0001, 0x0000 },					nullptr, 0x0000 },
				Entry{ true, 0x02, 0x371C, { 0x3734, 0x3735 },					{ 0x3736, 0x3737 },					{ 0x0008, 0x0040 },					nullptr, 0x0000 },
				Entry{ true, 0x01, 0x371D, { 0x3738, 0x3739, 0x373A, 0x4E30 },  { 0x373B, 0x373C, 0x373D, 0x4E31 }, { 0x0000, 0x0000, 0x0000, 0x0000 }, nullptr, 0x0000 },
			};

			static inline char* m_Sel = nullptr;
			static inline auto FadeOutAll = FindSymbol<void(*)()>("\x48\x83\xEC\x28\xE8\x00\x00\x00\x00\x83\xF8\x24\x75\x32\x48\x89\x5C\x24\x20", "xxxxx????xxxxxxxxxx");

			static void UpdateList()
			{
				auto _fetchListBuff = Tz::CmTop::GetListBuffer();
				auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);

				Tz::ScrollBar::SetPos(*Tz::CmTop::m_SclBar, _fetchSelectTop);

				for (auto i = 0x00; i < 0x09; i++)
				{
					for (auto z = 0x00; z < 0x04; z++)
					{
						auto _fetchSub = _fetchListBuff + 0x4360 + (0x220 * z) + (0x880 * i);

						dk::Sprite::setNum(_fetchSub, *Tz::CmTop::m_DummySeq);
						*reinterpret_cast<char**>(_fetchSub + 0x1F8) = nullptr;
					}

					auto _fetchCurrChild = Children[_fetchSelectTop + i];
					auto _fetchLabel = reinterpret_cast<char**>(_fetchListBuff + 0x1258 + (0x220 * i));

					*_fetchLabel = YS::MESSAGE::GetData(_fetchCurrChild.TitleID);

					for (auto z = 0x00; z < _fetchCurrChild.Count; z++)
					{
						auto _fetchButton = _fetchListBuff + 0x4380 + (0x220 * z) + (0x880 * i);

						switch (_fetchCurrChild.Count)
						{
						case 0x01:
							dk::Sprite::setNum(_fetchButton - 0x20, 0x0105);
							break;
						case 0x02:
							dk::Sprite::setNum(_fetchButton - 0x20, 0x00FE + (m_Sel[_fetchSelectTop + i] == z));
							break;
						case 0x03:
							dk::Sprite::setNum(_fetchButton - 0x20, 0x0101 + (m_Sel[_fetchSelectTop + i] == z));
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

						*reinterpret_cast<char**>(_fetchButton + 0x1D8) = YS::MESSAGE::GetData(_fetchCurrChild.SelectorIDs[_fetchSelectTop + i == Children.size() - 1 ? m_Sel[Children.size() - 1] : z]);

						*reinterpret_cast<float*>(_fetchButton + 0x1E4) = 0x00;
						*reinterpret_cast<float*>(_fetchButton + 0x1E0) = static_cast<float>(_fetchParamEx);
					}

					auto _fetchItemPtr = Tz::Select::GetItemPtr(*Tz::CmTop::m_MenuPtr, i);
					auto _fetchSelSeq = Tz::CmConfig::GetSelSeq(i, _fetchSelectTop);

					Tz::MenuUtil::SetSprtParent(_fetchItemPtr, _fetchSelSeq);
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
						auto _fetchCurrChild = Children[_fetchSelectTop + _fetchCurrent];

						switch (_fetchCurrChild.Count)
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
			
			static void Setup()
			{
				auto _fetchListBuff = Tz::CmTop::GetListBuffer();

				Tz::SelHist::Create(0x00, -1, false);

				Tz::CmConfig::GetConfig();
				Tz::CmConfig::CreateList();

				int _fetchCurPos = Tz::CmTop::GetCurPos(0x24);
				Tz::Select::SetCurrent(*Tz::CmTop::m_MenuPtr, _fetchCurPos, false, -1, -1);

				int _fetchCurTopPos = Tz::CmTop::GetCurTopPos(0x24);
				Tz::Select::SetSelectTop(*Tz::CmTop::m_MenuPtr, _fetchCurTopPos);

				Tz::Select::SetSelectMax(*Tz::CmTop::m_MenuPtr, Children.size());
				Tz::Select::SetPageMode(*Tz::CmTop::m_MenuPtr, false);
				Tz::Select::SetSizeOnPage(*Tz::CmTop::m_MenuPtr, Children.size() <= 0x09 ? Children.size() : 0x09);

				auto _fetchLayout = Tz::Layout::getLayout(*Tz::CmTop::m_Lay);
				auto _fetchSeqUnit = YI::LAYOUT::GetSequenceUnit(_fetchLayout, *Tz::CmTop::m_SeqUnit);
				auto _fetchImzPtr = *reinterpret_cast<char**>(_fetchLayout + 0x48);
				auto _fetchImage = YI::IMAGE_FREEZE::GetImage(_fetchImzPtr, *Tz::CmTop::m_ImgUnit);

				Tz::ScrollBar::Create(*Tz::CmTop::m_SclBar, *Tz::MenuItem::m_pri + 0x01, _fetchSeqUnit, _fetchImage, Tz::CmTop::GetScrBarSeqTbl(), Children.size(), Children.size() <= 0x09 ? Children.size() : 0x09, _fetchListBuff);

				Tz::Select::SetDisableButton(*Tz::CmTop::m_MenuPtr, 0x10);

				auto _fetchEnable = Tz::Select::GetEnableButton(*Tz::CmTop::m_MenuPtr);
				auto _fetchValue = _fetchEnable | 0xC0000;

				if (Tz::Select::GetSelectPos(*Tz::CmTop::m_MenuPtr) == Children.size() - 0x01)
					_fetchValue = _fetchEnable & 0xFFF3FFFF;

				Tz::Select::SetEnableButton(*Tz::CmTop::m_MenuPtr, _fetchValue);
				Tz::CmConfig::UpdateList();
				Tz::MenuBase::SetSMode(0);
			}

			static void SetConfig()
			{
			}

			static bool SelCheck()
			{
				return false;
			}

			// LeaveAll

			static void Init()
			{
				if (!m_Sel)
					m_Sel = new char[0x100]();
			}

			static char* GetSelSeq(int pos, int top)
			{
				auto _fetchListBuff = Tz::CmTop::GetListBuffer();
				auto _fetchOffset = pos * 0x04;

				if (pos + top != Children.size() - 0x01)
					_fetchOffset += m_Sel[pos + top];

				return _fetchListBuff + 0x220 * _fetchOffset + 0x4360;
			}
			
			static void GetConfig()
			{

			}

			// FadeOutAll

			static void Exit()
			{
				if (m_Sel)
					delete[] m_Sel;
			}

			static void DrawUpdate(char* sel)
			{
				Tz::CmConfig::UpdateList();

				auto _fetchCurrent = Tz::Select::GetCurrent(*Tz::CmTop::m_MenuPtr);
				auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);

				auto _fetchCurrChild = Children[_fetchCurrent + _fetchSelectTop];
				auto _fetchCurrOption = m_Sel[_fetchCurrent + _fetchSelectTop];

				Tz::CMenuHelp::CreateLit(_fetchCurrChild.HelpMessageIDs[_fetchCurrOption], true);
				Tz::CmConfig::UpdateActive();

				auto _fetchEnable = Tz::Select::GetEnableButton(*Tz::CmTop::m_MenuPtr);

				if (Tz::Select::GetSelectPos(sel) == Children.size() - 0x01)
					_fetchEnable &= 0xFFF3FFFF;
				else
					_fetchEnable |= 0xC0000;

				Tz::Select::SetEnableButton(*Tz::CmTop::m_MenuPtr, _fetchEnable);
			}

			static void Ctrl()
			{
				auto _fetchSelect = Tz::Select::select(*Tz::CmTop::m_MenuPtr);
				auto _fetchSMode = Tz::MenuBase::GetSMode();

				if (_fetchSMode == 0x02)
				{
					auto _fetchNextMode = Tz::MenuBase::GetNextMode();

					if (Tz::CmTop::isExistListAll() || (*Tz::CmTop::m_MenuPtr && Tz::Select::isExist(*Tz::CmTop::m_MenuPtr)) || Tz::SelHist::isExist(0))
					{
						if (_fetchSelect != -1 || Tz::Select::isCursorMove(*Tz::CmTop::m_MenuPtr))
						{
							Tz::MenuBase::SavePad(0);
							Tz::CmTop::LeaveListAll();

							if (Tz::Select::isExist(*Tz::CmTop::m_MenuPtr))
							{
								Tz::Select::Leave(*Tz::CmTop::m_MenuPtr);
								return;
							}
						}
					}

					else
					{
						Tz::MenuBase::NextMode2Mode();
						Tz::Select::SetEnableButton(*Tz::CmTop::m_MenuPtr, 0x0073);

						if (_fetchNextMode == 0x00)
						{
							Tz::SelHist::Leave(0);
							Tz::CmTop::SetupTop();
							return;
						}
					}

					return;
				}

				if (_fetchSelect != -1 || Tz::Select::isCursorMove(*Tz::CmTop::m_MenuPtr))
				{
					auto _fetchListBuff = Tz::CmTop::GetListBuffer();

					if (!dk::Obj2D::isExist(_fetchListBuff) || *reinterpret_cast<short*>(_fetchListBuff + 0x01D4) != 0x00EA)
					{
						Tz::MenuUtil::SprtSetNum(_fetchListBuff, 0xEA);
						Tz::Select::Loop(*Tz::CmTop::m_MenuPtr);
						Tz::SelHist::Loop(-1);
					}
				}
				
				if (_fetchSMode == 0x00)
				{
					auto _fetchListBuff = Tz::CmTop::GetListBuffer();
					if (dk::Obj2D::isExist(_fetchListBuff))
					{
						if (*reinterpret_cast<short*>(_fetchListBuff + 0x01D4) == 0xEA)
						{
							Tz::MenuBase::IncSMode(1);

							auto _fetchSelectPos = Tz::Select::GetCurrent(*Tz::CmTop::m_MenuPtr);
							auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);

							auto _fetchCurrChild = Children[_fetchSelectPos + _fetchSelectTop];
							auto _fetchCurrOption = m_Sel[_fetchSelectPos + _fetchSelectTop];

							Tz::CMenuHelp::CreateLit(_fetchCurrChild.HelpMessageIDs[_fetchCurrOption], true);

							Tz::CmConfig::UpdateActive();
						}
					}
				}
				
				auto _fetchCursorMove = Tz::Select::isCursorMove(*Tz::CmTop::m_MenuPtr);
				auto _fetchPadSE = Tz::MenuBase::PadSE(_fetchSelect, _fetchCursorMove, true, nullptr, true);

				if (!Tz::MenuSound::isBeep(_fetchPadSE) && _fetchSelect >= -13)
				{
					if (_fetchSelect <= -12)
					{
						Tz::CmConfig::ChgConfig(_fetchSelect == -12);
						Tz::CmConfig::UpdateList();

						auto _fetchSelectPos = Tz::Select::GetCurrent(*Tz::CmTop::m_MenuPtr);
						auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);

						auto _fetchCurrChild = Children[_fetchSelectPos + _fetchSelectTop];
						auto _fetchCurrOption = m_Sel[_fetchSelectPos + _fetchSelectTop];

						Tz::CMenuHelp::CreateLit(_fetchCurrChild.HelpMessageIDs[_fetchCurrOption], true);

						if (Tz::MenuBase::isSavePad())
							Tz::MenuBase::ResetPad();

						return;
					}

					if (_fetchSelect == -4)
					{
						Tz::CmConfig::SetConfig();
						dk::Field2DD::readConfigCommand();
						Tz::MenuBase::SetExit();
					}

					else
					{
						if (_fetchSelect != -2)
						{
							if (Tz::MenuBase::isSavePad())
								Tz::MenuBase::ResetPad();

							return;
						}

						Tz::CmConfig::SetConfig();
						dk::Field2DD::readConfigCommand();
						Tz::CMenuHelp::FadeOut();
						Tz::CmTop::FadeOutPadHelp();
						Tz::SelHist::FadeOut(0);
						Tz::CmConfig::FadeOutAll();
						Tz::MenuBase::IncSMode(1);
						Tz::MenuBase::SetNextMode(0);
					}

					auto _fetchCurrent = Tz::Select::GetCurrent(*Tz::CmTop::m_MenuPtr);
					auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);

					Tz::CmTop::SaveCurPos(0x24, _fetchCurrent, _fetchSelectTop);
				}

				if (Tz::MenuBase::isSavePad())
					Tz::MenuBase::ResetPad();
			}

			static void CreateList()
			{
				auto _fetchListBuff = Tz::CmTop::GetListBuffer();
				auto _fetchSelectTop = Tz::Select::GetSelectTop(*Tz::CmTop::m_MenuPtr);

				Tz::MenuUtil::CreateSprt(_fetchListBuff, *Tz::MenuItem::m_pri - 0x02, *Tz::CmTop::m_SeqUnit, *Tz::CmTop::m_ImgUnit, *Tz::CmTop::m_Lay, 0x00E9, 0x00EA, 0x0000, 0x0000);

				for (auto i = 0x00; i < 0x09; i++)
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

						Tz::MenuUtil::CreateMess(_fetchSub, *Tz::MenuItem::m_pri - 0x01, *Tz::CmTop::m_SeqUnit, *Tz::CmTop::m_ImgUnit, *Tz::CmTop::m_Lay, _fetchSelectTop + i == Children.size() - 1 ? 0x102 : m_Sel[_fetchSelectTop + i] == z + 0x101, -1, -1, 0, 0);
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
					Tz::MenuUtil::SetSprtParent(_fetchItemPtr, Tz::CmConfig::GetSelSeq(i, _fetchSelectTop));

					*reinterpret_cast<int*>(_fetchItemPtr + 0x10) &= ~0x0010;
				}
			}

			static void ChgConfig(bool isLeft)
			{
				auto _fetchSelectPos = Tz::Select::GetSelectPos(*Tz::CmTop::m_MenuPtr);
				auto _fetchCurrChild = Children[_fetchSelectPos];

				if (isLeft)
					m_Sel[_fetchSelectPos] = m_Sel[_fetchSelectPos] == 0x00 ? _fetchCurrChild.Count - 0x01 : m_Sel[_fetchSelectPos] - 0x01;

				else
					m_Sel[_fetchSelectPos] = m_Sel[_fetchSelectPos] == _fetchCurrChild.Count - 0x01 ? 0x00 : m_Sel[_fetchSelectPos] + 0x01;
			}

			private:
			static bool _init()
			{
				ReplaceFunction("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x30\xE8\x00\x00\x00\x00\x45\x33\xC0\x33\xC9\x41\x8D\x50\xFF\xE8", "xxxxxxxxxxxxxxxx????xxxxxxxxxx", Setup, true);
				ReplaceFunction("\x40\x53\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x58\xE8\xCA\xF3\xF9\xFF\x48\x8B\x0D", "xxxxxxxxxxxxxxxxxxxxxxxxx", UpdateList, true);
				ReplaceFunction("\x48\x89\x5C\x24\x18\x57\x48\x83\xEC\x50\xE8\x00\x00\x00\x00\x48\x8B\xD8", "xxxxxxxxxxx????xxx", UpdateActive, true);
				ReplaceFunction("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\xE8\x00\x00\x00\x00\x48\x8B\x0D\x00\x00\x00\x00\xE8\x00\x00\x00\x00\x4C\x63\xC0\x48\x8B\x05\x00\x00\x00\x00\x49\x0F\xBE\x14\x00\x4B\x8D\x04\x80", "xxxxxxxxxx????xxx????x????xxxxxx????xxxxxxxxx", DrawUpdate, true);
				ReplaceFunction("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x30\x48\x8B\x0D\x00\x00\x00\x00\xE8\x00\x00\x00\x00\x8B\xF8\xE8\x00\x00\x00\x00\x8B\xF0\x83\xF8\x02\x0F\x85\xBD\x00\x00", "xxxxxxxxxxxxxxxxxx????x????xxx????xxxxxxxxxx", Ctrl, true);
				ReplaceFunction("\x48\x83\xEC\x28\xE8\x00\x00\x00\x00\xB9\x08\x00\x00\x00\xE8\x00\x00\x00\x00\x48\x89\x05\x00\x00\x00\x00\x48\x83\xC4\x28\xC3", "xxxxx????xxxxxx????xxx????xxxxx", Init, true);
				ReplaceFunction("\x48\x83\xEC\x28\x48\x8B\x0D\x00\x00\x00\x00\x48\x85\xC9\x74\x10\xE8\x00\x00\x00\x00\x48\xC7\x05\x00\x00\x00\x00\x00\x00\x00\x00\x48\x83\xC4\x28\xC3", "xxxxxxx????xxxxxx????xxx????xxxxxxxxx", Exit, true);
				return true;
			}

			static inline bool _doInit = _init();
		};
	}
}