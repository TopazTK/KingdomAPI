#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace Tz
    {
        struct __declspec(dllexport) PuzzlePiece
        {
            public:
            char PieceId;
            char Rot;
            char Filler[0x02];
        };
    };
}