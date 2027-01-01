#pragma once

#include <module_mgr.h>

#include <kingdom2/common/area.h>
#include <kingdom2/common/saveram.h>

#include <kingdom2/pc/converter.h>

#include <kingdom2/tozawa/cmenu_custom.h>

#include <kingdom2/yasui/libys/commandmenu.h>
#include <kingdom2/yasui/libys/obj.h>
#include <kingdom2/yasui/libys/summon.h>
#include <kingdom2/yasui/libys/target.h>
#include <kingdom2/yasui/libys/party.h>
#include <kingdom2/yasui/libys/item.h>
#include <kingdom2/yasui/libys/commandelem.h>
#include <kingdom2/yasui/libys/mission.h>
#include <kingdom2/yasui/libys/progress.h>
#include <kingdom2/yasui/libys/itemtable.h>
#include <kingdom2/yasui/libys/sacrifice.h>
#include <kingdom2/yasui/libys/status.h>
#include <kingdom2/yasui/libys/limittable.h>
#include <kingdom2/yasui/libys/mutex.h>
#include <kingdom2/yasui/libys/playercommand.h>
#include <kingdom2/yasui/libys/summontable.h>
#include <kingdom2/yasui/libys/objpart.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) FIELD_COMMAND
		{
			private:
            static bool _make_override_top(char* field_command, char* command_menu)
            {
                if (*reinterpret_cast<short*>(field_command + 0x0A1E) != 0x00)
                {
                    if (field_command + 0x0A1C)
                    {
                        for (int i = 0x00; i < 0x04; i++)
                        {
                            auto x = (i + 0x03) + ((i + 0x03) * 0x08);
                            x += 0x26C;
                            x *= 0x04;

                            auto _fetchOverride = field_command + x;

                            if (reinterpret_cast<short*>(_fetchOverride + 0x02))
                            {
                                auto _fetchCommand = *reinterpret_cast<short*>(_fetchOverride + 0x02);
                                auto _fetchCount = *reinterpret_cast<uint8_t*>(_fetchOverride + 0x04);

                                YS::COMMAND_MENU::add(command_menu, _fetchCommand, _fetchOverride + 0x0C, _fetchCount);
                            }
                        }

                        return true;
                    }

                    else
                        return false;
                }

                else
                    return false;
            }

            static void _make_attack(char* field_command, char* command_menu)
            {
                auto _fetchCommandId = 0x0001;

                if (!YS::PROGRESS::CheckFlag(0x0817) || YS::PROGRESS::CheckFlag(0x0821))
                {
                    auto _partRamPtr = *reinterpret_cast<char**>(field_command + 0xAE0);
                    auto _partAbiltyPtr = *reinterpret_cast<char**>(_partRamPtr + 0x05C0);

                    auto _fetchFormId = *reinterpret_cast<int*>(_partRamPtr + 0x0DE0);
                    auto _fetchMagicRecharge = *reinterpret_cast<float*>(_partRamPtr + 0x01C0);

                    auto _fetchAbilityBC = *reinterpret_cast<int*>(_partAbiltyPtr + 0x01DC);

                    if (AREA::Current->World == 0x09)
                        _fetchCommandId = 0x0088;

                    else if (_fetchFormId == 0x02)
                        _fetchCommandId = 0x016D;

                    else if (_fetchAbilityBC & 0x8000 && _fetchMagicRecharge > 0.00)
                        _fetchCommandId = 0x021D;
                }

                else
                    _fetchCommandId = 0x0068;

                YS::COMMAND_MENU::add(command_menu, _fetchCommandId, nullptr, 0x01);
            }

            static void _make_genie_form(char* field_command)
            {
                auto _fetchSearch = YS::OBJ::SearchByPart(0x00C9);

                if (YS::OBJ::is_exist(_fetchSearch))
                {
                    YS::TARGET::set_obj(field_command + 0x0BC0, _fetchSearch, 0);
                    *reinterpret_cast<int*>(field_command + 0x1B8) = 0x00;

                    char _fetchFormList[0x06];
                    auto _fetchFormCount = YS::SUMMON::MakeGenieFormList(_fetchFormList);

                    short _genieCommandList[] = { 0x0000, 0x0217, 0x0218, 0x0000, 0x0219, 0x021A, 0x0000 };

                    if (_fetchFormCount > 0)
                    {
                        for (int i = 0; i < _fetchFormCount; i++)
                        {
                            auto _fetchGenieForm = _fetchFormList[i];
                            auto _fetchGenieCommand = _genieCommandList[_fetchGenieForm];

                            YS::COMMAND_MENU::add(field_command + 0x1A8, _fetchGenieCommand, field_command + 0x0BC0, 0x01);
                        }
                    }
                }
            }

            static void _make_party(char* field_command)
            {
                *reinterpret_cast<int*>(field_command + 0x238) = 0x00;

                for (int i = 0x00; i < 0x03; i++)
                {
                    auto _fetchFriend = YS::PARTY::Get(i);

                    if (_fetchFriend == nullptr)
                        continue;

                    auto _fetchFlag = (*reinterpret_cast<uint32_t*>(_fetchFriend + 0x06C8) & 0x400000) == 0x00;
                    auto _fetchPointer = *reinterpret_cast<char**>(_fetchFriend + 0x05C0);

                    if (YS::OBJ::is_exist(_fetchFriend) && _fetchFlag && _fetchPointer)
                    {
                        *reinterpret_cast<char**>(field_command + 0x08 * *reinterpret_cast<int*>(field_command + 0x238) + 0x0B80) = _fetchFriend;

                        auto _fetchPartNum = YS::OBJ::get_part_num(_fetchFriend);
                        auto _fetchCommand = YS::OBJPART::GetTargetCommand(_fetchPartNum);

                        YS::COMMAND_MENU::add(field_command + 0x228, _fetchCommand, nullptr, 0x01);
                    }
                }
            };

            static void _make_changein(char* field_command)
            {
                *reinterpret_cast<int*>(field_command + 0x438) = 0x00;

                for (auto i = 0x01; i < 0x03; i++)
                {
                    auto _fetchMember = YS::MEMBER::Get(0xFFFFFFFF);
                    auto _fetchPart = YS::MEMBER::get_part(_fetchMember, i);

                    if (_fetchPart)
                    {
                        auto _fetchFriend = YS::FRIEND::GetByPart(_fetchPart);
                        auto _fetchCommand = YS::OBJPART::GetChangeinCommand(_fetchPart);

                        if (YS::OBJ::is_exist(_fetchFriend))
                        {
                            auto _fetchTarget = field_command + 0x14 * i + 0x0B98;
                            YS::TARGET::set_obj(_fetchTarget, _fetchFriend, 0);

                            auto _fetchCommandPtr = YS::COMMAND_MENU::add(field_command + 0x428, _fetchCommand, _fetchTarget, 1);

                            if (!YS::CHANGEIN::CanExec() || !YS::FRIEND::can_sacrifice(_fetchFriend))
                                _fetchCommandPtr[0x05] = 5;
                        }
                    }
                }

                YS::COMMAND_MENU::check_cursor(field_command + 0x428);
            };

            static void _make_magic(char* field_command)
            {
                *reinterpret_cast<int*>(field_command + 0x0B8) = 0x00;

                auto _nextItem = reinterpret_cast<short*>(field_command + 0xB68);

                while (*_nextItem)
                {
                    YS::COMMAND_MENU::add(field_command + 0x0A8, *_nextItem, nullptr, 1);
                    _nextItem++;
                }
            };

            static void _make_item(char* field_command)
            {
                *reinterpret_cast<int*>(field_command + 0x138) = 0x00;

                auto _partRamPtr = *reinterpret_cast<char**>(field_command + 0xAE0);
                auto _partyPartRam = YS::PARTY::get_partram(_partRamPtr);

                if (_partyPartRam[0x12])
                {
                    for (int i = 0; i < *(_partyPartRam + 0x12);)
                    {
                        auto _currPartyItem = *reinterpret_cast<short*>(_partyPartRam + 0x34 + i * 0x02);
                        auto _fetchItemTable = YS::ITEM_TABLE::Get(_currPartyItem);

                        if (!_fetchItemTable)
                        {
                            i++;
                            continue;
                        }

                        auto _fetchCommandId = *reinterpret_cast<short*>(_fetchItemTable + 0x10);

                        auto _fetchCommandElem = YS::COMMAND_ELEM::Get(_fetchCommandId);
                        auto _fetchExecute = *reinterpret_cast<short*>(_fetchCommandElem + 0x02);

                        if (_fetchExecute == 0x06)
                        {
                            i++;
                            continue;
                        }

                        auto _itemCount = 0x01;
                        auto _fetchNextItem = *reinterpret_cast<short*>(_partyPartRam + 0x34 + (i + 1) * 0x02);

                        while (_fetchNextItem == _currPartyItem)
                        {
                            _itemCount++;
                            _fetchNextItem = *reinterpret_cast<short*>(_partyPartRam + 0x34 + (i + _itemCount) * 0x02);

                            if (_partyPartRam[0x12] <= _itemCount)
                                break;
                        }

                        YS::COMMAND_MENU::add(field_command + 0x128, _fetchCommandId, nullptr, _itemCount);
                        i += _itemCount;
                    }
                }

                YS::COMMAND_MENU::check_cursor(field_command + 0x128);
            };

            static void _make_form(char* field_command)
            {
                auto _checkFormFlag = (*reinterpret_cast<uint32_t*>(field_command + 0x24) & 0x20) == 0x00;

                if (_checkFormFlag)
                {
                    *reinterpret_cast<int*>(field_command + 0x1B8) = 0x00;

                    auto _isMutexLocked = YS::MUTEX::is_lock(YS::MUTEX::CampMenu, 1) || YS::MUTEX::is_lock(YS::MUTEX::Limit, 0);
                    auto _isDisableKH1 = YS::MISSION::IsDisableKH1Form();

                    auto _fetchDrivePtr = *reinterpret_cast<char**>(field_command + 0x0AE0);
                    auto _fetchDriveIntPtr = PC::CONVERTER::INTPTR_TO_POINTER(*reinterpret_cast<uint32_t*>(_fetchDrivePtr + 0x0C));

                    auto _checkDriveFlag = (*reinterpret_cast<uint32_t*>(_fetchDrivePtr + 0x0C) & 0x0C) == 0;

                    if (!_isMutexLocked && !_isDisableKH1 && _checkDriveFlag)
                    {
                        *reinterpret_cast<uint32_t*>(field_command + 0x24) |= 0x20u;

                        for (int i = 0x01; i <= 0x06; i++)
                        {
                            short _formItemArr[] = { 0x0000, 0x001A, 0x001B, 0x0233, 0x001F, 0x001D, 0x001E };

                            if (YS::ITEM::GetNumBackyard(_formItemArr[i]))
                            {
                                auto _fetchItemTable = YS::ITEM_TABLE::Get(_formItemArr[i]);
                                auto _fetchCommandId = *reinterpret_cast<short*>(_fetchItemTable + 0x10);

                                auto _fetchCommandElem = YS::COMMAND_ELEM::Get(_fetchCommandId);
                                auto _fetchCommandStatus = YS::SACRIFICE::GetCommandStatus(_fetchCommandElem);

                                if (_fetchCommandStatus != 2)
                                {
                                    auto _fetchCommand = YS::COMMAND_MENU::add(field_command + 0x1A8, _fetchCommandId, nullptr, 0x01);

                                    if (_fetchCommandStatus == 1)
                                        *(_fetchCommand + 0x05) = 0x05;
                                }

                                *reinterpret_cast<uint32_t*>(field_command + 0x24) &= ~0x20u;
                            }
                        }
                    }
                }
            };

            static void _make_limit(char* field_command)
            {
                YS::LIMIT_TABLE::MakeMenu(field_command + 0x4A8);
            };

            static void _make_summon(char* field_command)
            {
                auto _fetchObjectPtr = *reinterpret_cast<char**>(field_command + 0x0AE0);

                if (YS::OBJ::can_control(_fetchObjectPtr))
                    YS::SUMMON_TABLE::MakeList(field_command + 0x0B76);

                *reinterpret_cast<int*>(field_command + 0x03B8) = 0x00;

                auto _nextItem = reinterpret_cast<short*>(field_command + 0x0B76);

                while (*_nextItem)
                {
                    YS::COMMAND_MENU::add(field_command + 0x03A8, *_nextItem, nullptr, 1);
                    _nextItem++;
                }
            };

            static void _make_top_a(char* field_command)
            {
                *reinterpret_cast<int*>(field_command + 0x0038) = 0x00;

                if (!make_override_top(field_command, field_command + 0x0028))
                {
                    auto _partRamPtr = *reinterpret_cast<char**>(field_command + 0xAE0);
                    auto _fetchFormId = *reinterpret_cast<int*>(_partRamPtr + 0x0DE0);
                    auto _fetchFormFlag = (*reinterpret_cast<int*>(field_command + 0x24) & 0x20) == 0x00;

                    make_attack(field_command, field_command + 0x0028);

                    if (_fetchFormId == 0x03)
                    {
                        *reinterpret_cast<int*>(field_command + 0x0638) = 0x00;

                        YS::COMMAND_MENU::make(field_command + 0x0628, YS::FIELD_COMMAND::LS_63_list);
                        YS::COMMAND_MENU::add(field_command + 0x0028, 0x02C3, nullptr, 0x01);
                    }

                    else
                        YS::COMMAND_MENU::add(field_command + 0x0028, *reinterpret_cast<short*>(field_command + 0xB68) ? 0x0002 : 0x0068, nullptr, 0x01);

                    YS::COMMAND_MENU::add(field_command + 0x0028, YS::PLAYER_COMMAND::is_disable_item(field_command) ? 0x0068 : 0x0003, nullptr, 0x01);

                    if (!_fetchFormFlag)
                        YS::COMMAND_MENU::add(field_command + 0x0028, 0x0068, nullptr, 0x01);

                    else
                    {
                        auto _fetchCommand = YS::COMMAND_MENU::add(field_command + 0x0028, _fetchFormId >= 0x01 ? 0x05 : 0x04, nullptr, 0x01);

                        if (_fetchFormId == 0x06 && *YS::STATUS::Mode)
                            *(_fetchCommand + 0x05) = 0x05;
                    }
                }
            };

            static void _make_top_b(char* field_command)
            {
                *reinterpret_cast<int*>(field_command + 0x0338) = 0x00;

                if (!make_override_top(field_command, field_command + 0x0328))
                {
                    auto _canUseLimits = !YS::PROGRESS::CheckFlag(0x0817) || YS::PROGRESS::CheckFlag(0x142B) || YS::PROGRESS::CheckFlag(0x2018);

                    make_attack(field_command, field_command + 0x0328);

                    YS::COMMAND_MENU::add(field_command + 0x0328, YS::SUMMON::GetMode() ? 0x013C : (*reinterpret_cast<int*>(field_command + 0x03B8) ? 0x0048 : 0x0068), nullptr, 0x01);

                    if (YS::SUMMON::GetMode() == 0x02)
                    {
                        auto _fetchSearch = YS::OBJ::SearchByPart(0x00C9);

                        if (YS::OBJ::is_exist(_fetchSearch))
                        {
                            make_genie_form(field_command);
                            YS::COMMAND_MENU::add(field_command + 0x0328, 0x025D, nullptr, 0x01);
                        }

                        else
                        {
                            auto _fetchCommand = YS::COMMAND_MENU::add(field_command + 0x0328, YS::PROGRESS::CanChangeFriend() ? 0x0049 : 0x0068, nullptr, 0x01);
                            _fetchCommand[0x05] = 5;
                        }
                    }

                    else
                        YS::COMMAND_MENU::add(field_command + 0x0328, YS::PROGRESS::CanChangeFriend() ? 0x0049 : 0x0068, nullptr, 0x01);

                    YS::COMMAND_MENU::add(field_command + 0x0328, _canUseLimits ? 0x0051 : 0x0068, nullptr, 0x01);
                }
            };

            static void _make_shortcut(char* field_command)
            {
                *reinterpret_cast<int*>(field_command + 0x2B8) = 0x00;

                for (int i = 0x00; i < 0x04; i++)
                {
                    auto _fetchShortcut = SAVERAM::SaveRam->Battle.ShortcutCommand[i];
                    auto _fetchCmdElem = YS::COMMAND_ELEM::Get(_fetchShortcut);

                    auto _itemCount = 0;
                    auto _fetchExecute = *reinterpret_cast<short*>(_fetchCmdElem + 0x02);

                    auto _partRamPtr = *reinterpret_cast<char**>(field_command + 0xAE0);
                    auto _partyPartRam = YS::PARTY::get_partram(_partRamPtr);

                    if (_fetchExecute == 0x03)
                    {
                        for (int z = 0; z < _partyPartRam[0x12];)
                        {
                            auto _currItemRam = *reinterpret_cast<short*>(_partyPartRam + 0x34 + z * 0x02);
                            auto _currItemTable = YS::ITEM_TABLE::Get(_currItemRam);
                            auto _currItemCommand = _currItemTable ? *reinterpret_cast<short*>(_currItemTable + 0x10) : 0xFF;

                            if (_currItemCommand != _fetchShortcut || _currItemCommand == 0xFF)
                            {
                                z++;
                                continue;
                            }

                            else
                                _itemCount++;

                            auto _nextItemRam = *reinterpret_cast<short*>(_partyPartRam + 0x34 + (z + 1) * 0x02);
                            auto _nextItemTable = YS::ITEM_TABLE::Get(_nextItemRam);
                            auto _nextItemCommand = _nextItemTable ? *reinterpret_cast<short*>(_nextItemTable + 0x10) : 0xFF;

                            while (_fetchShortcut == _nextItemCommand && _nextItemCommand != 0xFF)
                            {
                                _itemCount++;

                                _nextItemRam = *reinterpret_cast<short*>(_partyPartRam + 0x34 + (z + _itemCount) * 0x02);
                                _nextItemTable = YS::ITEM_TABLE::Get(_nextItemRam);
                                _nextItemCommand = _nextItemTable ? *reinterpret_cast<short*>(_nextItemTable + 0x10) : 0xFF;

                                if (_partyPartRam[0x12] <= _itemCount)
                                    break;
                            }

                            break;
                        }

                    }

                    else if (*reinterpret_cast<int*>(_partRamPtr + 0x0DE0) == 0x03)
                    {
                        _fetchShortcut = *reinterpret_cast<short*>(Tz::CmCustom::LS_KH1F_Shortcuts + 0x02 * i);
                        _itemCount = 1;
                    }

                    auto _fetchCommand = YS::COMMAND_MENU::add(field_command + 0x2A8, _fetchShortcut, nullptr, _itemCount);
                    _fetchCommand[0x06] = i + 1;
                }
            };

            static void _make(char* field_command)
            {
                auto _fetchMenuPtr = *reinterpret_cast<char**>(field_command + 0x0AE0);
                auto _fetchTablePtr = *reinterpret_cast<char**>(field_command + 0x0BD8);

                auto _fetchValidPtr = *reinterpret_cast<char**>(_fetchMenuPtr + 0x05C0);

                if (_fetchTablePtr)
                {
                    auto _fetchMenuLength = *reinterpret_cast<int*>(field_command + 0x0BE0);
                    YS::COMMAND_MENU::make_by_table(field_command + 0x528, _fetchTablePtr, _fetchMenuLength, nullptr);
                }

                else if (_fetchValidPtr)
                {
                    YS::FIELD_COMMAND::make_party(field_command);
                    YS::FIELD_COMMAND::make_changein(field_command);
                    YS::FIELD_COMMAND::make_magic(field_command);
                    YS::FIELD_COMMAND::make_item(field_command);
                    YS::FIELD_COMMAND::make_form(field_command);
                    YS::FIELD_COMMAND::make_limit(field_command);
                    YS::FIELD_COMMAND::make_summon(field_command);
                    YS::FIELD_COMMAND::make_top_a(field_command);
                    YS::FIELD_COMMAND::make_top_b(field_command);
                    YS::FIELD_COMMAND::make_shortcut(field_command);
                }
            }

			static bool _init()
			{
				ReplaceFunction("\x40\x57\x48\x83\xEC\x40\x48\x8B\x91\xD8\x0B\x00\x00", "xxxxxxxxxxxxx", _make);
				return true;
			}

            public:
            static inline auto LS_63_list = FindSymbol<short*>("\x40\x57\x48\x83\xEC\x40\x48\x8B\x91\xD8\x0B\x00\x00", "xxxxxxxxxxxxx", 0x43A);

            static inline auto make_override_top = &_make_override_top;
            static inline auto make_attack = &_make_attack;
            static inline auto make_genie_form = &_make_genie_form;
            static inline auto make_party = &_make_party;
            static inline auto make_changein = &_make_changein;
            static inline auto make_magic = &_make_magic;
            static inline auto make_item = &_make_item;
            static inline auto make_form = &_make_form;
            static inline auto make_limit = &_make_limit;
            static inline auto make_summon = &_make_summon;
            static inline auto make_top_a = &_make_top_a;
            static inline auto make_top_b = &_make_top_b;
            static inline auto make_shortcut = &_make_shortcut;
            static inline auto make = &_make;

            private:
            static inline bool _doInit = _init();
		};
	}
}