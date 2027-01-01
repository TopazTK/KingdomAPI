#pragma once

#include <module_mgr.h>

#include <kingdom2/ovl_gumibattle/record.h>

extern "C"
{
    namespace ryj
    {
        struct __declspec(dllexport) SAVERAM_GUMIBATTLE
        {
            public:
            gb::RECORD Record[0x36];
            char Item[0x100];
            char Treasure[0x50];
            char SaveFlag[0x08];
            char Advice[0x08];
        };
    };
}