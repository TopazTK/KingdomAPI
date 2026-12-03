#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace worldmap
    {
        class __declspec(dllexport) LockOnCamera
        {
            public:
            static inline auto start = FindSymbol<void (*)(char* obj, char* target)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x48\x8B\xFA\x48\x8B\xF1\xE8\x00\x00\x00\x00\x48\x8B\xC8", "xxxxxxxxxxxxxxxxxxxxxx????xxx");
        };
    }
}