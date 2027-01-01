#pragma once

#include <deque>
#include <module_mgr.h>

#include <kingdom2/common/menu.h>
#include <kingdom2/common/title.h>
#include <kingdom2/common/saveram.h>
#include <kingdom2/common/win/taskwin.h>
#include <kingdom2/ovl_title/title.h>
#include <kingdom2/ishi/image.h>
#include <kingdom2/ishi/sequence.h>
#include <kingdom2/tozawa/select.h>
#include <kingdom2/tozawa/layout.h>
#include <kingdom2/tozawa/layfile.h>
#include <kingdom2/tozawa/menu_cur.h>
#include <kingdom2/tozawa/light_cur.h>
#include <kingdom2/tozawa/menu_util.h>
#include <kingdom2/tozawa/menu_base.h>
#include <kingdom2/tozawa/menu_item.h>
#include <kingdom2/tozawa/menu_sound.h>
#include <kingdom2/harata/libdk/obj2d.h>
#include <kingdom2/harata/libdk/sprite.h>
#include <kingdom2/yasui/libys/message.h>
#include <kingdom2/yasui/libys/playerparam.h>
#include <kingdom2/ishi/layout.h>

extern "C"
{
    namespace Title
    {
        static inline auto s_PlateSeq = FindSymbol<short*>("\x48\x89\x5C\x24\x18\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x48\x8B\x05\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxx????", 0x284);
        static inline auto s_Plate2Seq = FindSymbol<short*>("\x48\x89\x5C\x24\x20\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x4C\x8B\x3D", "xxxxxxxxxxxxxxxxxxxxxxx", 0x25A);

        static inline auto s_LightSeqNum = FindSymbol<short*>("\x48\x89\x5C\x24\x10\x57\x48\x83\xEC\x40\x48\x8B\x05\x00\x00\x00\x00\x80\x78\x0C\x00\x74\x18\xE8\x00\x00\x00\x00", "xxxxxxxxxxxxx????xxxxxxx????", 0xB7);

        class __declspec(dllexport) NewGame
        {
            public:
            struct Entry
            {
                bool IsVisible;
                int Type;
                int Count;
                short TitleID;
                short FlairID;
                short SelectorIDs[0x04];
                short HelpMessageIDs[0x04];
                int Toggles[0x04];
                Entry* Child;
                int ChildSelect;
            };

            static inline deque<Entry> Children = deque<Entry>
            {
                Entry { true, 0x00, 0x04, 0x4330, 0x4380, { 0x4331, 0x4332, 0x4333, 0x4E33 }, { 0x4334, 0x4335, 0x4336, 0x4E34 }, { 0x0000, 0x0000, 0x0000, 0x0000 }, nullptr, 0x0000 },
                Entry { true, 0x00, 0x02, 0x4337, 0x4381, { 0x4338, 0x4339, 0x0000, 0x0000 }, { 0x433A, 0x433B, 0x0000, 0x0000 }, { 0x0001, 0x0000, 0x0000, 0x0000 }, nullptr, 0x0000 },
            };

            static inline auto FadeOutWin = FindSymbol<void(*)()>("\x48\x83\xEC\x38\x48\x8B\x0D\x00\x00\x00\x00\x48\x89\x5C\x24\x40\x48\x85\xC9\x74\x27\xE8\x00\x00\x00\x00", "xxxxxxx????xxxxxxxxxxx????", 0x285);

            static inline auto m_Info = FindSymbol<char**>("\x48\x89\x5C\x24\x18\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x48\x8B\x05\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxx????", 0x3EB);
            static inline auto m_Lay = FindSymbol<char**>("\x48\x89\x5C\x24\x20\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x4C\x8B\x3D", "xxxxxxxxxxxxxxxxxxxxxxx", 0x1D);
            static inline auto m_Light = FindSymbol<char**>("\x48\x83\xEC\x38\x48\x8B\x0D\x00\x00\x00\x00\x48\x89\x5C\x24\x40\x48\x85\xC9\x74\x27\xE8\x00\x00\x00\x00", "xxxxxxx????xxxxxxxxxxx????", 0x2EC);
            static inline auto m_SeqTbl = FindSymbol<char**>("\x48\x89\x5C\x24\x20\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x4C\x8B\x3D", "xxxxxxxxxxxxxxxxxxxxxxx", 0x14);
            static inline auto m_SelPtr = FindSymbol<char**>("\x48\x89\x5C\x24\x20\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x4C\x8B\x3D", "xxxxxxxxxxxxxxxxxxxxxxx", 0x270);
            static inline auto m_MenuPtr = FindSymbol<char**>("\x40\x53\x48\x83\xEC\x20\x48\x8B\x0D\x00\x00\x00\x00\x48\x81\xC1\x40\x04\x00\x00\xE8\x00\x00\x00\x00", "xxxxxxxxx????xxxxxxxx????", 0x19);

            static inline int* m_Config;

            static int _getSelect(short titleId)
            {
                for (auto _fetchIndex = 0x00; _fetchIndex < Children.size(); _fetchIndex++)
                {
                    auto _fetchTitle = Children[_fetchIndex].TitleID;

                    if (_fetchTitle == titleId)
                        return m_Config[_fetchIndex];
                }

                return -1;
            }

            static bool Control(char* task)
            {
                Title::NewGame::Init();
                TASK::sleep(task, 0x00);

                Title::NewGame::SetupConfig();

                while (!Title::NewGame::CtrlMode())
                {
                    YI::IMAGE_CACHE::Clear();
                    Title::NewGame::Draw(task);
                    TASK::sleep(task, 0x00);
                }

                auto _fetchReturn = *reinterpret_cast<char*>(*m_Info + 0x0D) != 0x00;

                Title::NewGame::FadeOutWait(task);
                Title::NewGame::Exit();

                return _fetchReturn;
            }

            static void FadeOutWait(char* task)
            {
                Tz::MenuUtil::SprtFadeOut(*m_SeqTbl, 0x18);

                while (dk::Obj2D::isExist(*m_SeqTbl) || Title::NewGame::isExistWin() || Tz::Select::isExist(*m_MenuPtr) || Tz::Select::isExist(*m_SelPtr) || Tz::MenuCursor::isExist(0x00) || dk::Obj2D::isExist(*m_Light))
                    TASK::sleep(task, 0);

                if (dk::Obj2D::isExist(*m_Lay))
                {
                    auto _fetchDispose = *reinterpret_cast<char**>(*reinterpret_cast<char**>(*m_Lay) + 0x20);
                    reinterpret_cast<void(*)(char*)>(_fetchDispose)(*m_Lay);
                }

                TASK::sleep(task, 0);
            }

            static void Exit()
            {
                if (*m_SeqTbl)
                {
                    for (int i = Children.size(); i > 0x00; i--)
                        dk::SpriteMessage::Dispose(*m_SeqTbl + 0x660 + (0x440 * Children.size()) - 0x220 * i);

                    for (int i = Children.size(); i > 0x00; i--)
                        dk::SpriteMessage::Dispose(*m_SeqTbl + 0x660 + (0x220 * Children.size()) - 0x220 * i);

                    dk::SpriteMessage::Dispose(*m_SeqTbl + 0x440);
                    dk::SpriteMessage::Dispose(*m_SeqTbl + 0x220);
                    dk::SpriteMessage::Dispose(*m_SeqTbl);

                    delete[] *m_SeqTbl;
                    delete[] *m_Info;
                    delete[] *m_Light;

                    if (*m_MenuPtr)
                    {
                        Tz::Select::Dispose(*m_MenuPtr);
                        Tz::Select::Free(*m_MenuPtr);
                    }

                    if (*m_SelPtr)
                    {
                        Tz::Select::Dispose(*m_SelPtr);
                        Tz::Select::Free(*m_SelPtr);
                    }

                    if (*m_Lay)
                    {
                        auto _fetchFree = *reinterpret_cast<char**>(*reinterpret_cast<char**>(*m_Lay) + 0x18);
                        reinterpret_cast<void(*)(char*, int)>(_fetchFree)(*m_Lay, 0x01);
                    }

                    Tz::Select::End();
                    Tz::MenuCursor::Exit();
                    Tz::MenuItem::exit();
                }
            }

            static void Init()
            {
                auto _fetchManager2D = *reinterpret_cast<char**>(*dk::Obj2D::sm_manager_ptr + 0x28);
                auto _fetchAllocator2D = *reinterpret_cast<char**>(*reinterpret_cast<char**>(_fetchManager2D) + 0x08);

                auto _fetchAllocTitle = TITLE::GetAllocator();

                Tz::Select::Init(_fetchAllocTitle);
                Tz::MenuCursor::Init(_fetchAllocTitle, 0x01);

                *Tz::MenuItem::m_pri = 0x753C;
                Tz::MenuCursor::SetPri(0x754A, UINT32_MAX);

                auto _fetchAllocMenu = MENU::GetAllocator();
                Tz::MenuItem::init(_fetchAllocMenu);

                auto _fetchLayoutFile = Title::TitleFn::GetLayFile();
                auto _fetchLayoutBinarc = Tz::LayFile::getFileAddress(_fetchLayoutFile);

                Tz::LayFile::buildData(Tz::MenuItem::m_LayFile, _fetchLayoutBinarc);

                *m_Lay = Tz::Layout::Alloc(0xF8);

                if (*m_Lay)
                {
                    *reinterpret_cast<char***>(*m_Lay) = Tz::Layout::VTABLE;

                    YI::IMAGE_FREEZE::Constructor(*m_Lay + 0x20);
                    YI::LAYOUT::Constructor(*m_Lay + 0x50);
                }

                *m_MenuPtr = Tz::Select::Alloc(0x48);
                *m_SelPtr = Tz::Select::Alloc(0x48);

                if (*m_MenuPtr)
                    Tz::Select::Constructor(*m_MenuPtr, 0x04, true);

                if (*m_SelPtr)
                    Tz::Select::Constructor(*m_SelPtr, 0x02, true);

                Tz::Select::SetMoveKey(*m_SelPtr, 0x80, 0x40, 0x00, 0x00);

                *m_Light = new char[0x220]();

                if (*m_Light)
                    Tz::LightCur::Constructor(*m_Light);

                m_Config = new int[Children.size()]();

                *m_Info = new char[0x10]();
                *m_SeqTbl = new char[0x660 + 0x440 * Children.size()]();

                if (*m_SeqTbl)
                {
                    dk::SpriteMessage::Constructor(*m_SeqTbl);
                    dk::SpriteMessage::Constructor(*m_SeqTbl + 0x220);
                    dk::SpriteMessage::Constructor(*m_SeqTbl + 0x440);

                    for (int i = 0; i < Children.size(); i++)
                        dk::SpriteMessage::Constructor(*m_SeqTbl + 0x660 + 0x220 * i);

                    for (int i = 0; i < Children.size(); i++)
                        dk::SpriteMessage::Constructor(*m_SeqTbl + 0x660 + (0x220 * Children.size()) + 0x220 * i);
                }

                *reinterpret_cast<char*>(*m_Info + 0x0C) = 0x00;
                *reinterpret_cast<char*>(*m_Info + 0x0D) = 0x00;

                *reinterpret_cast<int*>(*m_Info) = 0x00;
            }

            static void Draw(char* task)
            {
                if (*reinterpret_cast<char*>(*m_Info + 0x0C) > 0x00)
                {
                    Tz::MenuCursor::DeleteAll();
                    Tz::LightCur::FadeOut(*m_Light);
                }

                if (Tz::MenuCursor::isExist(0x00) || *reinterpret_cast<int*>(*m_Info + 0x04) != 0x01)
                {
                    switch (*reinterpret_cast<int*>(*m_Info + 0x04))
                    {
                        case 0x02:
                            Tz::MenuCursor::DeleteAll();
                            Tz::LightCur::FadeOut(*m_Light);
                            break;

                        case 0x00:
                            Tz::MenuCursor::DeleteAll();
                            Tz::LightCur::Leave(*m_Light);
                            break;
                    }
                }

                else
                {
                    auto _getCurrentPtr = Tz::Select::GetCurrentItemPtr(**m_Info == Children.size() ? *m_SelPtr : *m_MenuPtr);

                    Tz::MenuCursor::Create(0x00, 0x00, 0x00, *m_Lay, 0x08, 0x08);
                    Tz::MenuCursor::SetParent(0x00, _getCurrentPtr);

                    if (!dk::Obj2D::isExist(*m_Light))
                    {
                        Tz::LightCur::Create(*m_Light, 0x754A, 0x00, 0x00, *m_Lay, s_LightSeqNum, 0x00, 0x00);
                        Tz::LightCur::setParent(*m_Light, _getCurrentPtr);
                    }
                }

                if (*reinterpret_cast<int*>(*m_Info + 0x04) == 0x01)
                {
                    auto _fetchMainPtr = **m_Info == Children.size() ? *m_SelPtr : *m_MenuPtr;

                    if (Tz::Select::isCursorMove(_fetchMainPtr))
                    {
                        auto _getCurrentPtr = Tz::Select::GetCurrentItemPtr(_fetchMainPtr);

                        Tz::Select::SetAllSeq(_fetchMainPtr, true, 0x02, false, UINT32_MAX);
                        Tz::Select::SetSeqNum(_fetchMainPtr, Tz::Select::GetCurrent(_fetchMainPtr), true, true, 0x02, false, UINT32_MAX);

                        if (Tz::MenuCursor::isExist(0x00))
                            Tz::MenuCursor::SetParent(0x00, _getCurrentPtr);

                        if (dk::Obj2D::isExist(*m_Light))
                            Tz::LightCur::setParent(*m_Light, _getCurrentPtr);

                        if (**m_Info != Children.size())
                        {
                            m_Config[**m_Info] = Tz::Select::GetCurrent(*m_MenuPtr);
                            Title::NewGame::UpdateHelpMsg();
                        }
                    }
                }
            }

            static void CreateBase()
            {
                if (!dk::Obj2D::isExist(*m_Lay))
                {
                    auto _fetchLayFile = Title::TitleFn::GetLayFile();
                    auto _fetchLayout = Tz::LayFile::getLadAddress(_fetchLayFile, 0x00);
                    auto _fetchFreeze = Tz::LayFile::getImzAddress(_fetchLayFile, 0x00);

                    Tz::Layout::create(*m_Lay, 0x7532, _fetchLayout, _fetchFreeze, 0x09, 0x00);
                    Tz::Layout::setNextNum(*m_Lay, -1);
                    Tz::Layout::SetImageCache(*m_Lay);
                }

                if (!dk::Obj2D::isExist(*m_SeqTbl))
                {
                    Tz::MenuUtil::CreateMess(*m_SeqTbl, 0x753B, 0x00, 0x00, *m_Lay, 0x16, 0x17, 0xC32E, 0x00, 0x00);

                    *reinterpret_cast<int*>(*m_SeqTbl + 0x0010) &= ~0x18;
                    *reinterpret_cast<int*>(*m_SeqTbl + 0x0214) = 0x02;
                }
            };

            static void SetupConfig()
            {
                Title::NewGame::CreateBase();

                auto _constTitle = *m_SeqTbl + 0x220;
                auto _constBackdrop = *m_SeqTbl + 0x440;

                Tz::MenuUtil::CreateMess(_constBackdrop, *Tz::MenuItem::m_pri, 0x00, 0x00, *m_Lay, 0x1C, 0x1D, UINT32_MAX, 0x00, 0x00);
                Tz::MenuUtil::CreateMess(_constTitle, *Tz::MenuItem::m_pri, 0x00, 0x00, *m_Lay, 0x19, UINT32_MAX, Children[**m_Info].TitleID, 0x00, 0x00);

                *reinterpret_cast<int*>(_constTitle + 0x0010) &= ~0x18;
                *reinterpret_cast<int*>(_constBackdrop + 0x0010) &= ~0x18;

                *reinterpret_cast<int*>(_constTitle + 0x0214) = 0x02;
                *reinterpret_cast<int*>(_constBackdrop + 0x0214) = 0x02;

                *reinterpret_cast<float*>(_constBackdrop + 0x0200) = (float)YI::SEQUENCE::GetParamX(_constBackdrop + 0x20);

                Tz::MenuUtil::SetSprtParent(_constTitle, _constBackdrop);

                if (Children[**m_Info].Type == 0x00 || Children[**m_Info].Count > 0x02)
                {
                    Tz::Select::SetMoveKey(*m_MenuPtr, 0x10, 0x20, 0x00, 0x00);
                    *reinterpret_cast<float*>(_constBackdrop + 0x0204) = (float)YI::SEQUENCE::GetParamY(_constBackdrop + 0x20);

                    for (auto NEWorIndex = 0; NEWorIndex < Children[**m_Info].Count; NEWorIndex++)
                    {
                        Tz::Select::SetItem(*m_MenuPtr, NEWorIndex, 0x00, 0x00, *m_Lay, Children[**m_Info].SelectorIDs[NEWorIndex], s_PlateSeq, s_PlateSeq + 0x04);

                        auto _fetchItemPtr = Tz::Select::GetItemPtr(*m_MenuPtr, NEWorIndex);
                        auto _fetchOffset = YI::SEQUENCE::GetParamCr(_fetchItemPtr + 0x20) * Children[**m_Info].Count / -2;

                        *reinterpret_cast<int*>(_fetchItemPtr + 0x0010) &= ~0x18;
                        *reinterpret_cast<int*>(_fetchItemPtr + 0x01CC) = (YI::SEQUENCE::GetParamCr(_fetchItemPtr + 0x20) * NEWorIndex) + _fetchOffset;

                        *reinterpret_cast<int*>(_fetchItemPtr + 0x0214) = 0x02;
                        *reinterpret_cast<float*>(_fetchItemPtr + 0x0200) = (float)YI::SEQUENCE::GetParamEx(_fetchItemPtr + 0x20);

                        Tz::MenuUtil::SetSprtParent(_fetchItemPtr, _constBackdrop);
                    }

                    Tz::Select::SetCurrent(*m_MenuPtr, m_Config[**m_Info], true, 0x00, 0x02);
                    Title::NewGame::UpdateHelpMsg();
                }

                else if (Children[**m_Info].Type == 0x01)
                {
                    Tz::Select::SetMoveKey(*m_MenuPtr, 0x80, 0x40, 0x00, 0x00);
                    *reinterpret_cast<float*>(_constBackdrop + 0x0204) = -60;

                    for (auto NEWorIndex = 0x00; NEWorIndex < 0x02; NEWorIndex++)
                    {
                        Tz::Select::SetItem(*m_MenuPtr, NEWorIndex, 0, 0, *m_Lay, Children[**m_Info].SelectorIDs[NEWorIndex], s_Plate2Seq, s_Plate2Seq + 0x04);

                        auto _fetchItemPtr = Tz::Select::GetItemPtr(*m_MenuPtr, NEWorIndex);

                        *reinterpret_cast<int*>(_fetchItemPtr + 0x214) = 0x02;
                        *reinterpret_cast<int*>(_fetchItemPtr + 0x010) &= ~0x18;

                        *reinterpret_cast<float*>(_fetchItemPtr + 0x200) = (float)YI::SEQUENCE::GetParamEx(_fetchItemPtr + 0x20);
                        *reinterpret_cast<int*>(_fetchItemPtr + 0x1C8) = (0x01 - NEWorIndex) * YI::SEQUENCE::GetParamCr(_fetchItemPtr + 0x20);

                        Tz::MenuUtil::SetSprtParent(_fetchItemPtr, _constBackdrop);
                    }

                    Tz::Select::SetCurrent(*m_MenuPtr, m_Config[**m_Info], true, 0x00, 0x02);
                    Title::NewGame::UpdateHelpMsg();
                }

                *reinterpret_cast<int*>(*m_Info + 0x04) = 0x00;
            };

            static void SetupResult()
            {
                auto _constBackdrop = *m_SeqTbl + 0x440;
                Tz::MenuUtil::CreateMess(_constBackdrop, *Tz::MenuItem::m_pri, 0x00, 0x00, *m_Lay, 0x1C, 0x1D, UINT32_MAX, 0x00, 0x00);

                *reinterpret_cast<int*>(_constBackdrop + 0x0214) = 2;
                *reinterpret_cast<int*>(_constBackdrop + 0x0010) &= ~0x18;

                *reinterpret_cast<float*>(_constBackdrop + 0x0200) = (float)YI::SEQUENCE::GetParamX(_constBackdrop + 0x20);
                *reinterpret_cast<float*>(_constBackdrop + 0x0204) = (float)YI::SEQUENCE::GetParamY(_constBackdrop + 0x20);

                auto _visibleCount = ranges::count_if(Children, [](Entry _fetchEntry) { return _fetchEntry.IsVisible; });

                for (auto _trueIndex = 0x00, _vauxIndex = 0x00; _trueIndex < Children.size(); _trueIndex++)
                {
                    if (!Children[_trueIndex].IsVisible)
                        continue;

                    auto _constEntry = *m_SeqTbl + 0x0660 + (0x0220 * _trueIndex);
                    auto _constLabel = *m_SeqTbl + 0x0660 + (0x0220 * Children.size()) + (0x0220 * _trueIndex);

                    Tz::MenuUtil::CreateMess(_constEntry, *Tz::MenuItem::m_pri, 0x00, 0x00, *m_Lay, 0x1A, UINT32_MAX, Children[_trueIndex].FlairID, 0x00, 0x00);
                    Tz::MenuUtil::CreateMess(_constLabel, *Tz::MenuItem::m_pri, 0, 0, *m_Lay, 0x0D, UINT32_MAX, Children[_trueIndex].SelectorIDs[m_Config[_trueIndex]], 0, 0);

                    *reinterpret_cast<int*>(_constEntry + 0x010) &= ~0x18;
                    *reinterpret_cast<int*>(_constLabel + 0x010) &= ~0x10;

                    Tz::MenuUtil::SetSprtParent(_constLabel, _constEntry);
                    Tz::MenuUtil::SetSprtParent(_constEntry, _constBackdrop);

                    *reinterpret_cast<int*>(_constEntry + 0x1CC) = -1 + (28 * (_visibleCount * -0.5)) + 28 * _vauxIndex;

                    *reinterpret_cast<int*>(_constLabel + 0x1C8) = YI::SEQUENCE::GetParamX(_constEntry + 0x20);
                    *reinterpret_cast<int*>(_constLabel + 0x1CC) = YI::SEQUENCE::GetParamY(_constEntry + 0x20);

                    _vauxIndex++;
                }

                for (auto NEWorIndex = 0x00; NEWorIndex < 0x02; NEWorIndex++)
                {
                    Tz::Select::SetItem(*m_SelPtr, NEWorIndex, 0, 0, *m_Lay, 0xC384 - NEWorIndex, s_Plate2Seq, s_Plate2Seq + 0x04);

                    auto _fetchItemPtr = Tz::Select::GetItemPtr(*m_SelPtr, NEWorIndex);

                    *reinterpret_cast<int*>(_fetchItemPtr + 0x214) = 0x02;
                    *reinterpret_cast<int*>(_fetchItemPtr + 0x010) &= ~0x18;

                    *reinterpret_cast<float*>(_fetchItemPtr + 0x200) = (float)YI::SEQUENCE::GetParamEx(_fetchItemPtr + 0x20);
                    *reinterpret_cast<int*>(_fetchItemPtr + 0x1C8) = NEWorIndex * YI::SEQUENCE::GetParamCr(_fetchItemPtr + 0x20);

                    Tz::MenuUtil::SetSprtParent(_fetchItemPtr, _constBackdrop);
                }

                Tz::Select::SetCurrent(*m_SelPtr, 0x01, true, 0x00, 0x02);

                Title::NewGame::UpdateHelpMsg();
                *reinterpret_cast<int*>(*m_Info + 0x04) = 0x00;
            }

            static bool isExistWin()
            {
                if (!dk::Obj2D::isExist(*m_SeqTbl + 0x440) && !dk::Obj2D::isExist(*m_SeqTbl + 0x220))
                {
                    for (auto _fetchIndex = 0x00; _fetchIndex <= Children.size(); _fetchIndex++)
                    {
                        if (_fetchIndex == Children.size())
                        {
                            if (Tz::Select::isExist(*m_MenuPtr) || Tz::Select::isExist(*m_SelPtr))
                                return true;

                            else
                                return false;
                        }

                        if (dk::Obj2D::isExist(*m_SeqTbl + 0x660 + (0x220 * _fetchIndex)))
                            return true;

                        if (dk::Obj2D::isExist(*m_SeqTbl + 0x660 + (0x220 * Children.size()) + (0x220 * _fetchIndex)))
                            return true;
                    }
                }

                else
                    return true;
            }

            static void UpdateHelpMsg()
            {
                if (dk::Obj2D::isExist(*m_SeqTbl + 0x440))
                    *reinterpret_cast<char**>(*m_SeqTbl + 0x0638) = YS::MESSAGE::GetData(**m_Info == Children.size() ? 0xC32F : Children[**m_Info].HelpMessageIDs[Tz::Select::GetSelectPos(*m_MenuPtr)]);
            }

            static void CtrlConfig()
            {
                auto _fetchSelect = Tz::Select::select(*m_MenuPtr);

                if (*reinterpret_cast<int*>(*m_Info + 0x04) == 0x02)
                {
                    if (!Title::NewGame::isExistWin())
                    {
                        **m_Info = *reinterpret_cast<int*>(*m_Info + 0x08);

                        if (*reinterpret_cast<int*>(*m_Info + 0x08) < 0x00)
                            *reinterpret_cast<char*>(*m_Info + 0x0C) = 0x01;

                        else if (*reinterpret_cast<int*>(*m_Info + 0x08) == Children.size())
                            Title::NewGame::SetupResult();

                        else
                            Title::NewGame::SetupConfig();
                    }
                }

                else
                {
                    auto _fetchCursorMove = _fetchSelect != -1 || Tz::Select::isCursorMove(*m_MenuPtr);
                    auto _isLoop = *reinterpret_cast<short*>(*m_SeqTbl + 0x614) == 0x1D;

                    if (*reinterpret_cast<short*>(*m_SeqTbl + 0x614) == 0x1D && Tz::Select::isExist(*m_MenuPtr))
                        _isLoop = Tz::Select::isLoop(*m_MenuPtr, 0x00);

                    if (_fetchCursorMove && !_isLoop)
                    {
                        Tz::MenuUtil::SprtSetNum(*m_SeqTbl + 0x440, 0x1D);

                        if (Tz::Select::isExist(*m_MenuPtr) && !Tz::Select::isLoop(*m_MenuPtr, 0x00))
                            Tz::Select::Loop(*m_MenuPtr);

                        _isLoop = true;
                    }

                    if (*reinterpret_cast<int*>(*m_Info + 0x04) == 0x00 && _isLoop)
                            *reinterpret_cast<int*>(*m_Info + 0x04) = 0x01;

                    auto _fetchPadSe = Tz::MenuBase::PadSE(_fetchSelect, Tz::Select::isCursorMove(*m_MenuPtr), false, nullptr, true);

                    if (!Tz::MenuSound::isBeep(_fetchPadSe) && _fetchSelect != -4)
                    {
                        if (_fetchSelect == -2)
                        {
                            if (Children[**m_Info].Child)
                                Children[**m_Info].Child->IsVisible = false;

                            Title::NewGame::FadeOutWin();
                            *reinterpret_cast<int*>(*m_Info + 0x04) = 0x02;

                            if (**m_Info == 0x00)
                                *reinterpret_cast<char*>(*m_Info + 0x0C) = 0x01;

                            else
                            {
                                if (**m_Info == 0x00)
                                    *reinterpret_cast<int*>(*m_Info + 0x08) = UINT32_MAX;

                                for (int i = **m_Info - 0x01; i >= 0x00; i--)
                                {
                                    if (Children[i].IsVisible)
                                    {
                                        *reinterpret_cast<int*>(*m_Info + 0x08) = i;
                                        return;
                                    }
                                }

                                *reinterpret_cast<int*>(*m_Info + 0x08) = UINT32_MAX;
                            }
                        }

                        else if (_fetchSelect != -1)
                        {
                            if (Children[**m_Info].Child)
                                    Children[**m_Info].Child->IsVisible = m_Config[**m_Info] == Children[**m_Info].ChildSelect;

                            Title::NewGame::FadeOutWin();
                            *reinterpret_cast<int*>(*m_Info + 0x04) = 0x02;

                            if (**m_Info == Children.size() - 0x01)
                                *reinterpret_cast<int*>(*m_Info + 0x08) = Children.size();

                            else
                            {
                                for (int i = **m_Info + 0x01; i < Children.size(); i++)
                                {
                                    if (Children[i].IsVisible)
                                    {
                                        *reinterpret_cast<int*>(*m_Info + 0x08) = i;
                                        return;
                                    }
                                }

                                *reinterpret_cast<int*>(*m_Info + 0x08) = Children.size();
                            }
                        }
                    }
                }
            }

            static void CtrlResult()
            {
                auto _fetchSelect = Tz::Select::select(*m_SelPtr);

                if (*reinterpret_cast<int*>(*m_Info + 0x04) == 0x02)
                {
                    if (!Title::NewGame::isExistWin())
                    {
                        **m_Info = *reinterpret_cast<int*>(*m_Info + 0x08);

                        if (*reinterpret_cast<int*>(*m_Info + 0x08) > Children.size())
                            *reinterpret_cast<char*>(*m_Info + 0x0C) = 0x01;

                        else
                            Title::NewGame::SetupConfig();
                    }
                }

                else
                {
                    auto _fetchCursorMove = _fetchSelect != -1 || Tz::Select::isCursorMove(*m_SelPtr);
                    auto _isLoop = *reinterpret_cast<short*>(*m_SeqTbl + 0x614) == 0x1D;

                    if (*reinterpret_cast<short*>(*m_SeqTbl + 0x614) == 0x1D && Tz::Select::isExist(*m_SelPtr))
                        _isLoop = Tz::Select::isLoop(*m_SelPtr, 0x00);

                    if (_fetchCursorMove && !_isLoop)
                    {
                        Tz::MenuUtil::SprtSetNum(*m_SeqTbl + 0x440, 0x1D);

                        if (Tz::Select::isExist(*m_SelPtr) && !Tz::Select::isLoop(*m_SelPtr, 0x00))
                            Tz::Select::Loop(*m_SelPtr);

                        _isLoop = true;
                    }

                    if (*reinterpret_cast<int*>(*m_Info + 0x04) == 0x00 && _isLoop)
                        *reinterpret_cast<int*>(*m_Info + 0x04) = 0x01;

                    auto _fetchPadSe = Tz::MenuBase::PadSE(_fetchSelect, Tz::Select::isCursorMove(*m_SelPtr), false, nullptr, true);

                    if (!Tz::MenuSound::isBeep(_fetchPadSe) && _fetchSelect != -4)
                    {
                        if (_fetchSelect == -2)
                        {
                            Title::NewGame::FadeOutWin();
                            *reinterpret_cast<int*>(*m_Info + 0x04) = 0x02;

                            if (**m_Info == 0x00)
                                *reinterpret_cast<char*>(*m_Info + 0x0C) = 0x01;

                            else
                            {
                                if (**m_Info == 0x00)
                                    *reinterpret_cast<int*>(*m_Info + 0x08) = UINT32_MAX;

                                for (int i = **m_Info - 0x01; i >= 0x00; i--)
                                {
                                    if (Children[i].IsVisible)
                                    {
                                        *reinterpret_cast<int*>(*m_Info + 0x08) = i;
                                        return;
                                    }
                                }

                                *reinterpret_cast<int*>(*m_Info + 0x08) = UINT32_MAX;
                            }
                        }

                        else if (_fetchSelect != -1)
                        {
                            Title::NewGame::FadeOutWin();
                            *reinterpret_cast<int*>(*m_Info + 0x04) = 0x02;

                            if (_fetchSelect)
                            {
                                *reinterpret_cast<char*>(*m_Info + 0x0C) = 0x01;
                                *reinterpret_cast<char*>(*m_Info + 0x0D) = 0x01;
                            }

                            else
                                *reinterpret_cast<int*>(*m_Info + 0x08) = 0x00;
                        }
                    }
                }
            }

            static bool CtrlMode()
            {
                if (*m_MenuPtr)
                {
                    if (!Tz::Select::isExist(*m_MenuPtr) && Tz::Select::GetItemMax(*m_MenuPtr) > 0x00)
                        Tz::Select::DelAll(*m_MenuPtr);
                }

                if (*m_SelPtr)
                {
                    if (!Tz::Select::isExist(*m_SelPtr) && Tz::Select::GetItemMax(*m_SelPtr))
                        Tz::Select::DelAll(*m_SelPtr);
                }

                if (**m_Info < Children.size())
                    CtrlConfig();

                else
                    CtrlResult();

                if (*reinterpret_cast<char*>(*m_Info + 0x0C) > 0x00)
                {
                    Tz::MenuCursor::DeleteAll();
                    Tz::LightCur::FadeOut(*m_Light);
                }

                return *reinterpret_cast<char*>(*m_Info + 0x0C) != 0x00;
            }
            
            static void SetConfig()
            {
                *reinterpret_cast<int*>(SAVERAM::SaveRam + 0x41A4) = 0x0408;

                for (int _fetchIndex = 0x00; _fetchIndex < Children.size(); _fetchIndex++)
                {
                    auto _fetchEntry = Children[_fetchIndex];

                    if (!_fetchEntry.IsVisible)
                        continue;

                    *reinterpret_cast<int*>(SAVERAM::SaveRam + 0x41A4) |= _fetchEntry.Toggles[m_Config[_fetchIndex]];
                }

                SAVERAM::SaveRam->System.GameLevel = m_Config[0x00];

                if (m_Config[0x00] == 0x03)
                    YS::PLAYERPARAM::Apply(0x07);
            }

            static inline auto GetSelect = &_getSelect;

            private:
                static bool _init()
                {
                    ReplaceFunction("\x40\x55\x48\x83\xEC\x30\x48\x89\x5C\x24\x40\x48\x8B\xD9\x4C\x89\x74\x24\x28\xE8", "xxxxxxxxxxxxxxxxxxxx", Control);
                    ReplaceFunction("\x48\x83\xEC\x28\xE8\x00\x00\x00\x00\x8B\x15\x00\x00\x00\x00\x48\x8B\xC8\xE8\x00\x00\x00\x00", "xxxxx????xx????xxxx????", SetConfig);
                    ReplaceFunction("\x48\x89\x5C\x24\x20\x56\x57\x41\x56\x48\x83\xEC\x30\xE8\x00\x00\x00\x00\x48\x8B\xC8\xE8\x00\x00\x00\x00", "xxxxxxxxxxxxxx????xxxx????", Init);
                    ReplaceFunction("\x40\x53\x48\x83\xEC\x20\x48\x8B\x0D\x00\x00\x00\x00\x48\x81\xC1\x40\x04\x00\x00\xE8\x00\x00\x00\x00", "xxxxxxxxx????xxxxxxxx????", UpdateHelpMsg);
                    ReplaceFunction("\x48\x83\xEC\x38\x48\x8B\x0D\x00\x00\x00\x00\x48\x89\x5C\x24\x40\x48\x85\xC9\x74\x27\xE8\x00\x00\x00\x00", "xxxxxxx????xxxxxxxxxxx????", CtrlMode);
                    ReplaceFunction("\x48\x89\x5C\x24\x10\x57\x48\x83\xEC\x40\x48\x8B\x05\x00\x00\x00\x00\x80\x78\x0C\x00\x74\x18\xE8\x00\x00\x00\x00", "xxxxxxxxxxxxx????xxxxxxx????", Draw);
                    ReplaceFunction("\x48\x89\x5C\x24\x18\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x48\x8B\x05\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxx????", SetupConfig);
                    ReplaceFunction("\x48\x89\x5C\x24\x20\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x4C\x8B\x3D\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxx????", SetupResult);
                    return true;
                }

            static inline bool _doInit = _init();
        };
    }
}
