#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) MESSAGEDRAW
        {
            public:
            static inline auto NEW = FetchFunctionFromCall<void(*)(char* messagedraw, int type, char* message, int size, int align)>("\x40\x56\x48\x81\xEC\xF0\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\xD0\x00\x00\x00\x48\x8B\xF1\x48\x8B\x89", "xxxxxxxxxxxx????xxxxxxxxxxxxxxxxx", 0x1F8);
            static inline auto set_line_space = FetchFunctionFromCall<void(*)(char* messagedraw, int space)>("\x40\x56\x48\x81\xEC\xF0\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\xD0\x00\x00\x00\x48\x8B\xF1\x48\x8B\x89", "xxxxxxxxxxxx????xxxxxxxxxxxxxxxxx", 0x20D);
            static inline auto draw = FetchFunctionFromCall<void(*)(char* messagedraw, int x, int y, int color)>("\x40\x56\x48\x81\xEC\xF0\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\xD0\x00\x00\x00\x48\x8B\xF1\x48\x8B\x89", "xxxxxxxxxxxx????xxxxxxxxxxxxxxxxx", 0x225);
        };
    }
}