#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) LIMIT_TABLE
        {
            public:
            static inline auto Get = FindSymbol<char*(*)(int command)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x20\x48\x8B\x05\x00\x00\x00\x00\x33\xED", "xxxxxxxxxxxxxxxxxxxxxxxxxxx????xx");
            static inline auto get_filename = FindSymbol<char*(*)(char* limitTable)>("\x48\x89\x5C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x40\x48\x8B\xF9\x0F\x29\x74\x24\x30\x8B\x09\x0F\x28\xF1\xE8", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x24);
            static inline auto MakeMenu = FindSymbol<void (*)(char* field_command)>("\x55\x41\x56\x41\x57\x48\x83\xEC\x20\x48\x8B\xE9\xE8\x00\x00\x00\x00\x48\x8B\xCD", "xxxxxxxxxxxxx????xxx");

            // static inline char* LIMIT_FNBUFFER = FindSymbol<char*>(reinterpret_cast<char*>(get_filename), 0x4D);
        };
    }
}