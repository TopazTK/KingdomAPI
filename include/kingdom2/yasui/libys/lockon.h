#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) LOCKON
        {
            public:
            static inline auto start = FindSymbol<void(*)(char* lockon, int state, char* target)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x83\x39\x00\x49\x8B\xF0\x8B\xFA\x48", "xxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto libra = FindSymbol<void(*)(char* lockon)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x48\x8B\x49\x28\x48\x85\xC9\x74\x0D\xE8\x00\x00\x00\x00\x48\xC7\x43\x28\x00\x00\x00\x00\x48\x8B\x4B\x38\x48\x83\xB9\xC0\x05\x00\x00\x00\x74\x67", "xxxxxxxxxxxxxxxxxxx????xxxxxxxxxxxxxxxxxxxxxx");
            static inline auto release = FindSymbol<void(*)(char* lockon)>("\x40\x53\x48\x83\xEC\x20\x83\x39\x00\x48\x8B\xD9\x74\x70", "xxxxxxxxxxxxxx");

            static inline auto check_lockon = FindSymbol<void(*)(char* lockon)>("\x48\x89\x5C\x24\x10\x48\x89\x74\x24\x18\x55\x57\x41\x56\x48\x8B", "xxxxxxxxxxxxxxxx");
        };
    }
}