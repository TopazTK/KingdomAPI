#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) Timer
        {
            public:
            static inline auto pauseOn = FindSymbol<void(*)(int flag)>("\x8B\x05\x00\x00\x00\x00\x0B\xC1\x89\x05", "xx????xxxx");
            static inline auto pauseOff = FindSymbol<void(*)(int flag)>("\x8B\x05\x00\x00\x00\x00\xF7\xD1\x23\xC1\x89\x05", "xx????xxxxxx");
        };
    }
}