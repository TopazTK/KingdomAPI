#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) INFORMATION_WINDOW
        {
            public:
                static inline auto init = FindSymbol<void(*)(char* infoWindow, char* message)>("\x48\x89\x5C\x24\x18\x57\x48\x81\xEC\xD0\x00\x00\x00\x48\x8B\x05", "xxxxxxxxxxxxxxxx");
        };
    }
}