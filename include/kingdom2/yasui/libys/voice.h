#pragma once

#include <module_mgr.h>

#include <kingdom2/ohori/sound.h>
#include <kingdom2/ohori/transfer.h>
#include <kingdom2/common/area.h>
#include <kingdom2/common/world.h>
#include <kingdom2/common/region.h>
#include <kingdom2/common/saveram.h>
#include <kingdom2/common/win/taskwin.h>
#include <kingdom2/yasui/libys/file.h>
#include <kingdom2/yasui/libys/areainfo.h>
#include <kingdom2/yasui/libys/objentry.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) VOICE
        {
            public:
            static inline auto Stop = FindSymbol<void(*)(char* voice) >("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x8B\x49\x14", "xxxxxxxxxxxx");
            static inline auto Cache = FindSymbol<char*>("\x85\xC9\x0F\x84\x93\x01\x00\x00\x41\x56\x48\x83\xEC\x70\x48\x8B", "xxxxxxxxxxxxxxxx", 0x059);
            static inline auto CurrentTask = FindSymbol<char**>("\x85\xC9\x0F\x84\x93\x01\x00\x00\x41\x56\x48\x83\xEC\x70\x48\x8B", "xxxxxxxxxxxxxxxx", 0x149);

            static inline auto Part = FindSymbol<char**>("\x85\xC9\x0F\x84\x93\x01\x00\x00\x41\x56\x48\x83\xEC\x70\x48\x8B", "xxxxxxxxxxxxxxxx", 0x0F0);

            static inline auto ReadCallback = FindSymbol<YS::FILE::ReadCallback>("\x85\xC9\x0F\x84\x93\x01\x00\x00\x41\x56\x48\x83\xEC\x70\x48\x8B", "xxxxxxxxxxxxxxxx", 0x135);

            static void ReadEntryId(short entryID, char* buff)
            {
                char _fileNameBuff[48];

                if (entryID)
                {
                    auto _fetchObject = YS::OBJENTRY::Get(entryID);

                    if (_fetchObject)
                    {
                        auto _entryPart = *reinterpret_cast<short*>(_fetchObject + 0x4C);

                        if (_entryPart <= 0x0E)
                        {
                            auto _areaInfo = AREAINFO::Get(-1, -1);
                            auto _areaVoice = *reinterpret_cast<short*>(_areaInfo + 0x30);

                            int _queueOffset = 0;

                            for (int i = 0; i < 3; i++)
                            {
                                auto _currentOffset = 0x0C * i;

                                auto _currentPart = *reinterpret_cast<short*>(YS::VOICE::Cache + _currentOffset + 0x04);
                                auto _currentVoice = *reinterpret_cast<short*>(YS::VOICE::Cache + _currentOffset + 0x08);

                                if (_currentPart == _entryPart && _currentVoice == _areaVoice)
                                {
                                    *reinterpret_cast<short*>(YS::VOICE::Cache + _currentOffset) |= 1u;
                                    return;
                                }
                            }

                            auto _cacheStart = YS::VOICE::Cache;
                            auto _cacheFinish = YS::VOICE::Cache + 0x24;

                            while (_cacheStart < _cacheFinish)
                            {
                                if ((*_cacheStart & 1) == 0x00)
                                    break;

                                _queueOffset++;
                                _cacheStart += 0x0C;
                            }

                            *reinterpret_cast<int*>(YS::VOICE::Cache + 0x0C * _queueOffset) |= 1;
                            *reinterpret_cast<int*>(YS::VOICE::Cache + 0x0C * _queueOffset + 0x04) = _entryPart;
                            *reinterpret_cast<int*>(YS::VOICE::Cache + 0x0C * _queueOffset + 0x08) = _areaVoice;

                            auto _worldName = WORLD::GetName(AREA::Current->World);

                            if (_entryPart < 0x03)
                                sprintf(_fileNameBuff, "voice/us/battle/%s%d_%s.win32.scd", _worldName, _areaVoice, YS::VOICE::Part[_entryPart]);

                            else
                            {
                                for (int i = 0x02; i < 0x13; i++)
                                {
                                    _worldName = WORLD::GetName(i);
                                    sprintf(_fileNameBuff, "voice/us/battle/%s%d_%s.win32.scd", _worldName, _areaVoice, YS::VOICE::Part[_entryPart]);

                                    if (YS::FILE::GetSize(_fileNameBuff))
                                        break;
                                }
                            }

                            YS::FILE::ReadBack(_fileNameBuff, buff, YS::VOICE::ReadCallback, &_queueOffset);

                            char* _currTask = *YS::VOICE::CurrentTask;
                            *(_currTask + 0x18) = 0x01;

                            while (*(_currTask + 0x18))
                            {
                                TASK::sleep(_currTask, 0);
                                _currTask = *YS::VOICE::CurrentTask;
                            }

                            if (_entryPart >= 0x03 && AREA::Current->World != 0x0F)
                            {
                                auto _fetchObject = YS::OBJENTRY::Get(0x0236);

                                if (_fetchObject)
                                {
                                    char _loadBuff[64];

                                    auto _entryPart = *reinterpret_cast<short*>(_fetchObject + 0x4C);

                                    auto _areaInfo = YS::AREAINFO::Get(-1, -1);
                                    auto _areaVoice = *reinterpret_cast<short*>(_areaInfo + 0x30);

                                    sprintf(_loadBuff, "voice/us/battle/%s%d_%s.win32.scd", _worldName, _areaVoice, YS::VOICE::Part[_entryPart]);

                                    auto _fetchSize = YS::FILE::GetSize(_loadBuff);
                                    auto _allocVSB = (char*)malloc(_fetchSize);

                                    YS::FILE::Read(_loadBuff, _allocVSB);
                                    SOUND::setTransfer(0x00, 0x03, _allocVSB, _fetchSize, nullptr, nullptr);

                                    while (*TRANSFER::s_trList != 0x00)
                                        TASK::sleep(_currTask, 5);

                                    return;
                                }
                            }
                        }
                    }
                }
            }

        private:
            static bool _init()
            {
                ReplaceFunction("\x85\xC9\x0F\x84\x93\x01\x00\x00\x41\x56\x48\x83\xEC\x70\x48\x8B", "xxxxxxxxxxxxxxxx", ReadEntryId);
                return true;
            }

            static inline bool _doInit = _init();
        };
    }
}