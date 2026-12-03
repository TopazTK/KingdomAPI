#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) FACE
        {
            public:
            static inline auto getFaceSed = FindSymbol<bool(*)(char* face, char** sqd, char* object)>("\x40\x55\x48\x83\xEC\x20\xC6\x81\x04\x03\x00\x00\x00\x49\x8B\xC0", "xxxxxxxxxxxxxxxx");
            static inline auto create = FindSymbol<void(*)(char* face, int priority, int type, char* object, int status, int group, int offset16x9)>("\x48\x89\x5C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x40\x8B\xF2\x44\x89\x81\x00\x03\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto reload = FindSymbol<void(*)(char* face, char* object, int status)>("\x48\x89\x5C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x40\x8B\xF2\x44\x89\x81\x00\x03\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto draw = FindSymbol<void(*)(char* face)>("\x48\x89\x5C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x40\x8B\xF2\x44\x89\x81\x00\x03\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto update = FindSymbol<void(*)(char* face)>("\x48\x89\x5C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x40\x8B\xF2\x44\x89\x81\x00\x03\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
        };
    }
}