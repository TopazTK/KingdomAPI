#pragma once

#include <module_mgr.h>

#include <kingdom2/ishi/sequence.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) NEXT_EXP
        {
            public:
            static inline auto VTABLE = FindSymbol<void**>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x20\xE8\x00\x00\x00\x00\x48\x8B\x05", "xxxxxxxxxxxxxxxxxxxxxxxxx????xxx", 0x151);
            static inline auto draw = reinterpret_cast<void (*)(char* next_exp)>(VTABLE + 0x02); // Parsed from VTABLE because it can't be reliably sigscanned and nothing else calls it.

            private:
            static void _draw(char* nextExp)
            {
                auto _applyAspect = (YI::SEQUENCE::DRAW_OFFSET * -1) + 85;

                auto _activeX = YI::SEQUENCE::GetActiveX(nextExp + 0x0058) + *reinterpret_cast<int*>(nextExp + 0x0200);
                auto _activeY = YI::SEQUENCE::GetActiveY(nextExp + 0x0058) + *reinterpret_cast<int*>(nextExp + 0x0204);

                auto _positionX = *reinterpret_cast<int*>(nextExp + 0x01F8) + _activeX;
                auto _positionY = *reinterpret_cast<int*>(nextExp + 0x01FC) + _activeY;

                auto _articleCount = *reinterpret_cast<int*>(nextExp + 0x0DB0);

                for (int i = 0; i < _articleCount; i++)
                {
                    auto _fetchSqd = nextExp + 0x03C0 + 0x01A0 * i;
                    auto _fetchOffsetX = nextExp + 0x0D90 + 0x0004 * i;

                    *reinterpret_cast<int*>(_fetchSqd - 0x04) = *reinterpret_cast<int*>(_fetchOffsetX) + _positionX + _applyAspect;
                    *reinterpret_cast<int*>(_fetchSqd) = _positionY;

                    YI::SEQUENCE::Draw(_fetchSqd - 0x0190);
                }
            }

            static bool _init()
            {
                VTABLE[0x02] = _draw;
                return true;
            }

            static inline bool _doInit = _init();
        };
    }
}