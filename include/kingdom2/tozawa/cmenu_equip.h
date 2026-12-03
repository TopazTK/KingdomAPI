#pragma once

#include <module_mgr.h>

using namespace std;

extern "C"
{
    namespace Tz
    {
        class __declspec(dllexport) CmEquip
        {
            public:
            static inline auto UpdateHelpMess = FindSymbol<void(*)()>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x40\x45\x32", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
        };
    }
}