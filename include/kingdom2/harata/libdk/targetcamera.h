#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) TargetCamera
        {
            public:
            static inline auto change = FindSymbol<void (*)(char* target)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x8B\x0D", "xxxxxxxxxxx");
        };
    }
}