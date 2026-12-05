#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace Title
    {
        class __declspec(dllexport) TitleFn
        {
            public:
                static inline auto m_Cur = FindSymbol<char*>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x48\x8B\xF1\x33\xC9\xE8\x00\x00\x00\x00\x33\xC9\x48\x8B\xF8\xE8\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxx????xxxxxx????", 0x210);
                static inline auto GetLayFile = FindSymbol<char* (*)()>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x40\xE8\x00\x00\x00\x00\xE8", "xxxxxxxxxxx????x", 0x61);
        };
    }
}
