#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class  __declspec(dllexport) LEVEL_UP
        {
            public:
            static inline auto VTABLE = FindSymbol<char**>("\x40\x53\x57\x48\x83\xEC\x28\x48\x8B\x05", "xxxxxxxxxx", 0x56);
            static inline auto draw = reinterpret_cast<void(*)(char* levelUp)>(VTABLE + 0x02); // Parsed from VTABLE because it can't be reliably sigscanned and nothing else calls it.
        };

        class  __declspec(dllexport) LEVEL_UP_FORM
        {
            public:
            static inline auto draw = reinterpret_cast<void(*)(char* levelUp)>(dk::LEVEL_UP::VTABLE + 0x08);
        };

        class  __declspec(dllexport) LEVEL_UP_SUMMON
        {
            public:
            static inline auto draw = reinterpret_cast<void(*)(char* levelUp)>(dk::LEVEL_UP::VTABLE + 0x0E);
        };
    }
}