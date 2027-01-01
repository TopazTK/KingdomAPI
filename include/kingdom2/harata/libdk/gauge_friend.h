#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) GAUGE_FRIEND
        {
            public:
            static inline auto Constructor = FindSymbol<char*(*)(char* gaugeFriend)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x20\x33\xED\x48\x8D\x05\x00\x00\x00\x00\x89\x69\x10", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxx");
            static inline auto create = FindSymbol<void(*)(char* gaugeFriend, char* obj, int number)>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x48\x89\x74\x24\x20\x48\x89\x4C\x24\x08\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x40\x41\xB9\x01\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
        };
    }
}