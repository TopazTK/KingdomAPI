#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace Tz
    {
        class __declspec(dllexport) LayFile
        {
            public:
            static inline auto buildData = FindSymbol<void(*)(char* layout, char* data)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xC2\x48\x89\x51\x08\x48\x8B\xD9\xBA\x1C\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxx");
            static inline auto getFileAddress = FindSymbol<char* (*)(char* layfile)>("\x48\x89\x5C\x24\x20\x56\x57\x41\x56\x48\x83\xEC\x30\xE8\x00\x00\x00\x00\x48\x8B\xC8\xE8\x00\x00\x00\x00", "xxxxxxxxxxxxxx????xxxx????", 0x5A);
            static inline auto getLadAddress = FindSymbol<char* (*)(char* layfile, int n)>("\x48\x89\x5C\x24\x18\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x48\x8B\x05\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxx????", 0x3B);
            static inline auto getImzAddress = FindSymbol<char* (*)(char* layfile, int n)>("\x48\x89\x5C\x24\x18\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x50\x48\x8B\x05\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxx????", 0x4D);
        };
    };
}