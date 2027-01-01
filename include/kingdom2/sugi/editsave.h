#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace Ts
    {
        struct __declspec(dllexport) EDITSAVE
        {
            public:
            struct __declspec(dllexport) USERDATA
            {
                char CoreLevel;
                char KeyMode;
                bool EditorStartup;
                char Padding[0x01];
                char Padding2[0x86];
                char Config[0x10];
                bool MemoEntry[0x10];
                bool MemoNew[0x10];
                char PlanStatus[0x80];
                char temporary[0x20];
            };

            char Ver;
            char Padding[0x03];
            Ts::EDITSAVE::USERDATA UserData;
            char Padding2[0x02];
            char GumiShipPlan[0x7F20];
            char TinyShipPlan[0x2AC0];
        };
    };
}