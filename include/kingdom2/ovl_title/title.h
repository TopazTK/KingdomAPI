#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace Title
    {
        class __declspec(dllexport) TitleFn
        {
            public:
                static inline auto GetLayFile = FetchFunctionFromCall<char* (*)()>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x40\xE8\x00\x00\x00\x00\xE8", "xxxxxxxxxxx????x", 0x61);
        };
    }
}
