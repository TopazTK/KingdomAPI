#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) TIMER
        {
            public:
            static inline auto update = FindSymbol<void(*)(char* timer)>("\x40\x55\x53\x56\x57\x41\x56\x48\x8B\xEC\x48\x83\xEC\x60\x48\x8B\xD9\xE8", "xxxxxxxxxxxxxxxxxx");
            static inline auto getTime = FindSymbol<int(*)()>("\x40\x55\x53\x56\x57\x41\x56\x48\x8B\xEC\x48\x83\xEC\x60\x48\x8B\xD9\xE8", "xxxxxxxxxxxxxxxxxx", 0x10A);
            static inline auto isDown = FindSymbol<bool(*)()>("\x40\x55\x53\x56\x57\x41\x56\x48\x8B\xEC\x48\x83\xEC\x60\x48\x8B\xD9\xE8", "xxxxxxxxxxxxxxxxxx", 0x27F);
        };
    }
}