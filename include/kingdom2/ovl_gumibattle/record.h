#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace gb
    {
        struct __declspec(dllexport) RECORD
        {
            public:
            int Score;
            short AppearEnemyTotal;
            short DestroyedEnemyTotal;
            short AppearEnemyRed;
            short DestroyedEnemyRed;
            short AppearEnemyGold;
            short DestroyedEnemyGold;
            short AppearBonusItem;
            short GetBonusItem;
            short DamageFrequency;
            short EraseShotFrequency;
            char StageNo;
            char MissionLv;
            char Medal;
            char Rank;
            char MissionClear;
            char Recorded;
            char CanPlay;
            char Reserve;
            float TreasureComplete;
            char Padding[0x1C];
        };
    };
}