#pragma once

#include <module_mgr.h>

#include <kingdom2/tozawa/puzzle_piece.h>

extern "C"
{
    namespace Tz
    {
        struct __declspec(dllexport) MenuSRamSaveLst
        {
            public:
            int Filler : 0x17;
            int ChgWorldName : 0x01;
            int FileFace : 0x08;
        };

        struct __declspec(dllexport) MenuSRamConfig
        {
            public:
            short DispX;
            short DispY;
            int Filler : 0x15;
            int SummonEffect : 0x02;
            int CameraVRev : 0x01;
            int CameraHRev : 0x01;
            int CommandGra : 0x01;
            int RightStick : 0x01;
            int Camera : 0x01;
            int NaviMode : 0x01;
            int SoundMode : 0x02;
            int Vibration : 0x01;
        };

        struct __declspec(dllexport) MenuSRamCamp
        {
            char StockItemFlg[0x50];
            char SoraAbilityFlg[0x0C];
            char FriendAbilityFlg[0x48];
            char FormAbilityFlg[0x24];
            char TutorialFlg[0x04];
            char StatusFlg[0x04];
            short SoraAbilityNum[0x50];
            short FriendbilityNum[0x240];
            short FormAbilityNum[0x120];
        };

        struct __declspec(dllexport) MenuSRamShop
        {
            char ItemSaw[0x10];
            char DrawInfoFlg;
            char Padding[0x03];
        };

        struct __declspec(dllexport) MenuSRamSynthesis
        {
            char ItemFindFlg[0x08];
            char ClearConditionFlg[0x08];
            char RecipeFindFlg[0x0C];
            char ListFindFlg[0x0C];
            char RecipeNewFlg[0x0C];
            char EnableStatFlg[0x08];
            int MogExp;
            int ItemCnt[0x40];
            int ItemTotalCnt[0x40];
            char MogLv;
            char EnableTopSelFlg;
            char Padding[0x02];
        };

        struct __declspec(dllexport) MenuSRamJiminy
        {
            char DicFindFlg[0x40];
            char WorldFindFlg[0x04];
            char AlbumFindFlg[0x40];
            char BattleReportFindFlg[0x04];
            char MiniGameFindFlg[0x0C];
            char QuestFindFlg[0x18];
            char StoryFindFlg[0x40];
            char TreasureFindFlg[0x40];
            char MapFindFlg[0x10];
            char AnsemFindFlg[0x04];
            char MenuItemFindFlg[0x04];
            char PuzzlePieceFlg[0x50];
            char PuzzleInfoFlg[0x50];
            char PuzzleCompleteFlg[0x02];
            char StatusFlg[0x02];
            Tz::PuzzlePiece PuzzleImageInfo[0x1E0];
        };

        struct __declspec(dllexport) MenuSRam
        {
            public:
            Tz::MenuSRamSaveLst SaveLst;
            Tz::MenuSRamConfig Config;
            Tz::MenuSRamCamp Camp;
            char SMenu[0x08];
            Tz::MenuSRamShop Shop;
            Tz::MenuSRamSynthesis Synthesis;
            Tz::MenuSRamJiminy Jiminy;
        };
    };
}