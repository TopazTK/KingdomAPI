#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) ENEMYBASE
        {
            public:
                static inline auto _OVR__dead = FetchRelativePointer<char* (*)(char* enemy)>("\x40\x57\x48\x83\xEC\x20\x48\x8B\xF9\x8B\x89\x38\x0D\x00\x00\xE8", "xxxxxxxxxxxxxxxx", 0x94);
        };
    }
}