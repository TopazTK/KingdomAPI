#pragma once

#include <module_mgr.h>

#include <kingdom2/ohori/sound.h>
#include <kingdom2/ishi/sequence.h>
#include <kingdom2/yasui/libys/messagedraw.h>

extern "C"
{
    namespace dk
    {
        class __declspec(dllexport) INFORMATION_WINDOW
        {
            public:
            static inline auto init = FindSymbol<void(*)(char* infoWindow, char* message)>("\x48\x89\x5C\x24\x18\x57\x48\x81\xEC\xD0\x00\x00\x00\x48\x8B\x05", "xxxxxxxxxxxxxxxx");

            private:
            static void _initFunc(char* infoWindow, char* message)
            {
                if (!YI::SEQUENCE::CAN_DRAW && !MENU::isRunning())
                    return;

                auto _applyAspect = (YI::SEQUENCE::DRAW_OFFSET * -1) + 85;

                char _messageDrawInst[0x100];

                SOUND::systemSePlay(0x22);
                *reinterpret_cast<int*>(infoWindow + 0x049C) &= ~2;
                *reinterpret_cast<int*>(infoWindow + 0x02B0) &= ~0x0040;
                YS::MESSAGEDRAW::Constructor(_messageDrawInst, 0x00, message, 0, 0x00);

                int _paramX = YI::SEQUENCE::GetParamX(infoWindow + 0x0060);
                auto _messageEndPoint = *reinterpret_cast<int*>(_messageDrawInst + 0x70);

                *reinterpret_cast<float*>(infoWindow + 0x0240) = static_cast<float>(_paramX);

                *reinterpret_cast<int*>(infoWindow + 0x0498) = _paramX - _messageEndPoint;
                *reinterpret_cast<float*>(infoWindow + 0x04A0) = 180.0;
            }

            static bool _init()
            {
                ReplaceFunction("\x48\x89\x5C\x24\x18\x57\x48\x81\xEC\xD0\x00\x00\x00\x48\x8B\x05", "xxxxxxxxxxxxxxxx", _initFunc);
                return true;
            }

            static inline bool _doInit = _init();
        };
    }
}