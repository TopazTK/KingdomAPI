#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) GET_MUNNY
        {
            public:
            static inline auto VTABLE = FindSymbol<char**>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x20\xE8\x00\x00\x00\x00\x48\x8B\x05", "xxxxxxxxxxxxxxxxxxxxxxxxx????xxx", 0x1D2);
            static inline auto draw = reinterpret_cast<void (*)(char* get_munny)>(VTABLE + 0x03); // Parsed from VTABLE because it can't be reliably sigscanned and nothing else calls it.
        };
    }
}