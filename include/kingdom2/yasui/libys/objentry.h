#pragma once

#include <module_mgr.h>

#include <kingdom2/common/region.h>
#include <kingdom2/common/saveram.h>
#include <kingdom2/yasui/libys/file.h>
#include <kingdom2/yasui/libys/cachebuff.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) OBJENTRY
        {
            public:
            static inline auto Get = FindSymbol<char*(*)(int objentryId)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x1E2);
            static inline auto GetFriendPriority = FindSymbol<int(*)(short objentryId)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x111);
            static inline auto ReadRequestWeapon = FindSymbol<char*(*)(int part, int hand, short id, int pri, int bank)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x169);

            static inline auto get_apdx = FindSymbol<char*(*)(char* objentryEntry, char* buff)>("\x40\x57\x48\x83\xEC\x20\x0F\xB6\x41\x48", "xxxxxxxxxx");
            static inline auto get_mdlx = FindSymbol<char*(*)(char* objentryEntry, char* buff)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x85\xD2\x48\x8D\x79\x08", "xxxxxxxxxxxxxxxxx");
            static inline auto get_mset = FindSymbol<char*(*)(char* objentryEntry, int objectID, char* buff)>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x20\x4D\x85\xC0\x48\x8D\x3D", "xxxxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto get_weapon_entry = FindSymbol<long long(*)(char* objentryEntry, int hand)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x66\x83\x79\x4E\x00", "xxxxxxxxxxxxxxx");

            static inline char* LS_43__buff = FindSymbol<char*>("\x40\x57\x48\x83\xEC\x20\x0F\xB6\x41\x48", "xxxxxxxxxx", 0x23);
            static inline char* LS_41__buff = FindSymbol<char*>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x20\x4D\x85\xC0\x48\x8D\x3D", "xxxxxxxxxxxxxxxxxxxxxxxxxx", 0x17);
            static inline char* LS_44__buff = FindSymbol<char*>("\x4D\x8D\x47\x08\x48\x8D\x15\x00\x00\x00\x00\x48\x8D\x0D\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xE8\x00\x00\x00\x00\x85\xC0\x74\x36\xE8\x00\x00\x00\x00", "xxxxxxx????xxx????x????x????xxxxx????", 0x0B);

            static char* _new_get_mdlx(char* objentryEntry, char* buff)
            {
                auto _fetchSave = reinterpret_cast<char*>(SAVERAM::SaveRam);
                auto _fetchConfig = *reinterpret_cast<short*>(_fetchSave + 0x41A6);

                string _constructPath = _fetchConfig & 0x0200 ? "obj_2nd/%s.mdlx" : 
                                       (_fetchConfig & 0x0400 ? "obj_3rd/%s.mdlx" : "obj/%s.mdlx");

                char* _mdlxName = objentryEntry + 0x08;
                char* _useBuff = !buff ? LS_44__buff : buff;

                sprintf(_useBuff, _constructPath.c_str(), _mdlxName);

                if (!YS::FILE::GetSize(_useBuff))
                    sprintf(_useBuff, "obj/%s.mdlx", _mdlxName);

                return _useBuff;
            }

            static char* _new_get_apdx(char* objentryEntry, char* buff)
            {
                auto _fetchSave = reinterpret_cast<char*>(SAVERAM::SaveRam);
                auto _fetchConfig = *reinterpret_cast<short*>(_fetchSave + 0x41A6);

                string _encodedRegion = _fetchConfig & 0x0004 ? "jp" :
                                       (_fetchConfig & 0x0008 ? "es" :
                                       (_fetchConfig & 0x0010 ? "de" :
                                       (_fetchConfig & 0x0020 ? "bg" : "us")));

                char* _apdxName = objentryEntry + 0x08;
                char* _useBuff = !buff ? LS_43__buff : buff;

                const char* _regionStr = !REGION::Get() || REGION::Get() == 0x07 ? "fm" : reinterpret_cast<char*>(*REGION::Region);

                string _constructPath = _fetchConfig & 0x0200 ? "obj_2nd/%s.a.%s" : 
                                       (_fetchConfig & 0x0400 ? "obj_3rd/%s.a.%s" : "obj/%s.a.%s");

                if ((*(objentryEntry + 0x48) & 0x01) != 0x00)
                    return nullptr;

                sprintf(_useBuff, _constructPath.c_str(), _apdxName, _encodedRegion.c_str());

                if (!YS::FILE::GetSize(_useBuff))
                {
                    sprintf(_useBuff, _constructPath.c_str(), _apdxName, _regionStr);

                    if (!YS::FILE::GetSize(_useBuff))
                        sprintf(_useBuff, _constructPath.c_str(), _apdxName, "us");
                }

                if (!YS::FILE::GetSize(_useBuff))
                {
                    sprintf(_useBuff, "obj/%s.a.%s", _apdxName, _encodedRegion.c_str());

                    if (!YS::FILE::GetSize(_useBuff))
                    {
                        sprintf(_useBuff, "obj/%s.a.%s", _apdxName, _regionStr);

                        if (!YS::FILE::GetSize(_useBuff))
                            sprintf(_useBuff, "obj/%s.a.us", _apdxName);
                    }
                }

                return _useBuff;
            }

            static char* _new_get_mset(char* objentryEntry, int objectID, char* buff)
            {
                auto _fetchSave = reinterpret_cast<char*>(SAVERAM::SaveRam);
                auto _fetchConfig = *reinterpret_cast<short*>(_fetchSave + 0x41A6);

                char* _mdlxName = objentryEntry + 0x08;
                char* _msetName = objentryEntry + 0x28;

                char* _useBuff = !buff ? LS_41__buff : buff;

                string _fetchMSET = _fetchConfig & 0x0200 ? "obj_2nd/%s.mset" : 
                                   (_fetchConfig & 0x0400 ? "obj_3rd/%s.mset" : "obj/%s.mset");

                string _fetchMEMO = _fetchConfig & 0x0200 ? "obj_2nd/%s_MEMO.mset" : 
                                   (_fetchConfig & 0x0400 ? "obj_3rd/%s_MEMO.mset" : "obj/%s_MEMO.mset");

                if (!*_msetName)
                {
                    if ((objectID & 0x10000000) == 0x00)
                        return nullptr;

                    sprintf(_useBuff, _fetchMEMO.c_str(), _mdlxName);

                    if (!YS::FILE::GetSize(_useBuff))
                        sprintf(_useBuff, "obj/%s_MEMO.mset", _mdlxName);

                    LABEL_14:
                    return _useBuff;
                }

                auto _fetchNameMSET = string(_msetName);
                _fetchNameMSET.resize(_fetchNameMSET.size() - 0x05);

                sprintf(_useBuff, _fetchMSET.c_str(), _fetchNameMSET.c_str());

                if (!YS::FILE::GetSize(_useBuff))
                    sprintf(_useBuff, "obj/%s.mset", _fetchNameMSET.c_str());

                if ((objectID & 0x10000000) != 0x00)
                {
                    LABEL_12:
                    sprintf(_useBuff, _fetchMEMO.c_str(), _fetchNameMSET.c_str());

                    if (!YS::FILE::GetSize(_useBuff))
                        sprintf(_useBuff, "obj/%s_MEMO.mset", _fetchNameMSET.c_str());

                    goto LABEL_14;
                }

                if (objectID <= 0x31A)
                {
                    if (objectID > 0x318)
                        goto LABEL_10;

                    LABEL_9:
                    if ((objectID & 0x20000000) == 0x00)
                        goto LABEL_13;

                    goto LABEL_10;
                }

                if (objectID != 0x03EE)
                    goto LABEL_9;

                LABEL_10:
                if (*(objentryEntry + 0x04) != 0x00 && YS::CACHE_BUFF::GetStatus(_useBuff) < 2)
                    goto LABEL_12;

                LABEL_13:
                return _useBuff;
            }

        private:
            static bool _init()
            {

                auto _readRequestSub = FindSymbol<char*>("\x4D\x8D\x47\x08\x48\x8D\x15\x00\x00\x00\x00\x48\x8D\x0D\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xE8\x00\x00\x00\x00\x85\xC0\x74\x00\xE8\x00\x00\x00\x00", "xxxxxxx????xxx????x????x????xxx?x????");
                auto _cacheBuffStatus = FindSymbol<char*>("\x4C\x8D\x46\x08\x48\x8D\x15\x00\x00\x00\x00\x48\x8D\x0D\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xE8\x00\x00\x00\x00\x85\xC0\x74\x00\xE8\x00\x00\x00\x00", "xxxxxxx????xxx????x????x????xxx?x????");

                // === Patches the inlined [YS::OBJENTRY::get_mdlx] at [YS::OBJENTRY::ReadRequestSub] and [YS::OBJENTRY::GetCacheBuffStatus] to use the function instead. === //

                auto _fetchMdlxPtr = reinterpret_cast<char*>(get_mdlx);

                memset(_readRequestSub, 0x90, 0x56);
                memset(_cacheBuffStatus, 0x90, 0x56);

                // lea rcx, [r15]
                *reinterpret_cast<int*>(_readRequestSub) = 0x900F8D49;

                // lea rcx, [rsi]
                *reinterpret_cast<int*>(_cacheBuffStatus) = 0x900E8D48;

                // xor rdx, rdx
                *reinterpret_cast<int*>(_readRequestSub + 0x03) = 0x90D23148;
                *reinterpret_cast<int*>(_cacheBuffStatus + 0x03) = 0x90D23148;

                // call [YS::OBJENTRY::get_mdlx]

                *(_readRequestSub + 0x06) = 0xE8;
                *reinterpret_cast<int*>(_readRequestSub + 0x07) = _fetchMdlxPtr - (_readRequestSub + 0x0B);

                *(_cacheBuffStatus + 0x06) = 0xE8;
                *reinterpret_cast<int*>(_cacheBuffStatus + 0x07) = _fetchMdlxPtr - (_cacheBuffStatus + 0x0B);

                // xor rax, rax
                *reinterpret_cast<int*>(_readRequestSub + 0x0B) = 0x90C03148;
                *reinterpret_cast<int*>(_cacheBuffStatus + 0x0B) = 0x90C03148;

                // ========================================================================================================================================================== //

                ReplaceFunction("\x40\x57\x48\x83\xEC\x20\x0F\xB6\x41\x48", "xxxxxxxxxx", _new_get_apdx);
                ReplaceFunction("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x85\xD2\x48\x8D\x79\x08", "xxxxxxxxxxxxxxxxx", _new_get_mdlx);
                ReplaceFunction("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x20\x4D\x85\xC0\x48\x8D\x3D", "xxxxxxxxxxxxxxxxxxxxxxxxxx", _new_get_mset);

                // === Patches the inlined [YS::OBJENTRY::get_apdx] at [YS::OBJENTRY::ReadRequestSub] and [YS::OBJENTRY::GetCacheBuffStatus] to use the function instead. === //

                auto _fetchApdxPtr = reinterpret_cast<char*>(get_apdx);

                memset(_readRequestSub + 0xCA, 0x90, 0x62);
                memset(_cacheBuffStatus + 0xDA, 0x90, 0x62);

                // lea rcx, [r15]
                *reinterpret_cast<int*>(_readRequestSub + 0xCA) = 0x900F8D49;

                // lea rcx, [rsi]
                *reinterpret_cast<int*>(_cacheBuffStatus + 0xDA) = 0x900E8D48;

                // xor rdx, rdx
                *reinterpret_cast<int*>(_readRequestSub + 0xCA + 0x03) = 0x90D23148;
                *reinterpret_cast<int*>(_cacheBuffStatus + 0xDA + 0x03) = 0x90D23148;

                // call [YS::OBJENTRY::get_apdx]

                *(_readRequestSub + 0xCA + 0x06) = 0xE8;
                *reinterpret_cast<int*>(_readRequestSub + 0xCA + 0x07) = _fetchApdxPtr - (_readRequestSub + 0xCA + 0x0B);

                *(_cacheBuffStatus + 0xDA + 0x06) = 0xE8;
                *reinterpret_cast<int*>(_cacheBuffStatus + 0xDA + 0x07) = _fetchApdxPtr - (_cacheBuffStatus + 0xCA + 0x0B);

                // xor rax, rax
                *reinterpret_cast<int*>(_readRequestSub + 0xCA + 0x0B) = 0x90C03148;
                *reinterpret_cast<int*>(_cacheBuffStatus + 0xDA + 0x0B) = 0x90C03148;

                // ========================================================================================================================================================== //

                return true;
            }

            static inline bool _doInit = _init();
        };
    }
}