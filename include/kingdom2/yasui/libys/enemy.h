#pragma once

#include <module_mgr.h>

using namespace std;

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) ENEMY
        {
            public:
            static inline auto LastAttacker = FetchRelativePointer<char*>("\x40\x57\x48\x83\xEC\x20\x48\x8B\xF9\x8B\x89\x38\x0D\x00\x00\xE8", "xxxxxxxxxxxxxxxx", 0x34);

            static inline auto _OVR_exec_damage = FindSymbol<void (*)(char* enemy, char* damage)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xF9\x48\x8B\xDA\x8B\x4A\x20\xE8", "xxxxxxxxxxxxxxxxxxxx");
            static inline auto _OVR__dead = FindSymbol<void (*)(char* enemy)>("\x40\x57\x48\x83\xEC\x20\x48\x8B\xF9\x8B\x89\x38\x0D\x00\x00\xE8", "xxxxxxxxxxxxxxxx");
        };
    }
}