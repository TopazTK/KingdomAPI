#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) TARGET
        {
            public:
            static inline auto make_collision = FindSymbol<void(*)(char* lockon, char* target)>("\x40\x53\x48\x83\xEC\x50\xF3\x0F\x10\x05\x00\x00\x00\x00\x48\x8B\xD9", "xxxxxxxxxx????xxx");
            static inline auto is_parts = FindSymbol<bool(*)(char* target)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x8B\x49\x08\xE8\x8F\xF3\x0E\x00\x48\x85\xC0\x75\x6F", "xxxxxxxxxxxxx????xxxxx");
            static inline auto is_same = FindSymbol<bool(*)(char* first, char* second)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xD9\x48\x8B\xFA\x8B\x49\x08\xE8", "xxxxxxxxxxxxxxxxxxxx");
            static inline auto is_exist = FindSymbol<bool(*)(char* target)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x8B\x49\x08\xE8\x00\x00\x00\x00\x48\x85\xC0\x75\x76", "xxxxxxxxxxxxx????xxxxx");
            static inline auto search = FindSymbol<void(*)(char* target, int type, char* obj)>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x57\x48\x83\xEC\x20\x48\x63\xEA\x49\x8B\xD8\x48\x8B\xF9", "xxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto change_dir = FindSymbol<void(*)(char* currTarget, char* newTarget, char* obj, float* direction)>("\x40\x55\x53\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x8D\x6C\x24\xF0\x48\x81\xEC\x10\x01\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto change = FindSymbol<void(*)(char* currTarget, char* newTarget, char* obj, float direction)>("\x48\x8B\xC4\x55\x53\x56\x41\x54\x41\x55\x41\x56\x41\x57\x48\x8D\x68\xA8\x48\x81\xEC\x20\x01\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
            static inline auto set_obj = FindSymbol<void(*)(char* target, char* obj, int group)>("\x48\x89\x5C\x24\x18\x57\x48\x81\xEC\x80\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x44\x24\x78", "xxxxxxxxxxxxxxxx????xxxxxxxx", 0x73);
        };
    }
}
