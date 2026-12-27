#pragma once

#include <module_mgr.h>
#include <kingdom2/ishi/sequence.h>

extern "C"
{
	namespace dk
	{
        class __declspec(dllexport) CIRCLE_MASK
        {
            public:
            static inline auto draw = FindSymbol<void (*)(char* MASK)>("\x40\x57\x48\x83\xEC\x50\x48\x8B\xF9\x48\x8B\x89\x40\x02", "xxxxxxxxxxxxxx");

            private:
            static void _draw(char* MASK)
            {
                if (!YI::SEQUENCE::CAN_DRAW && !MENU::isRunning())
                    return;

                auto _fetchSprite = *reinterpret_cast<char**>(MASK + 0x0240);

                auto _instanceMain = *reinterpret_cast<char**>(MASK + 0x0020);
                auto _instanceSub = *reinterpret_cast<char**>(MASK + 0x0140);

                if (_fetchSprite)
                {
                    auto _fetchAspect = *reinterpret_cast<int*>(_fetchSprite + 0x024C);
                    auto _applyAspect = _fetchAspect == 0x00 ? 0x00 : (_fetchAspect > 0x00 ? YI::SEQUENCE::DRAW_OFFSET : YI::SEQUENCE::DRAW_OFFSET * -1);

                    auto _activeX = YI::SEQUENCE::GetActiveX(_fetchSprite + 0x20) + *reinterpret_cast<int*>(_fetchSprite + 0x01C0) + _applyAspect;
                    auto _activeY = YI::SEQUENCE::GetActiveY(_fetchSprite + 0x20) + *reinterpret_cast<int*>(_fetchSprite + 0x01C4);

                    *reinterpret_cast<short*>(MASK + 0x002C) = _activeX;
                    *reinterpret_cast<short*>(MASK + 0x002E) = _activeY;

                    if (*reinterpret_cast<int*>(MASK + 0x0248) == 1)
                    {
                        *reinterpret_cast<short*>(MASK + 0x014C) += _activeX;
                        *reinterpret_cast<short*>(MASK + 0x014E) += _activeY;
                    }

                    reinterpret_cast<void(*)(char*)>(*reinterpret_cast<char**>(_instanceMain + 0x08))(MASK + 0x0020);

                    if (*reinterpret_cast<int*>(MASK + 0x0248) == 1)
                        reinterpret_cast<void(*)(char*)>(*reinterpret_cast<char**>(_instanceSub + 0x08))(MASK + 0x0140);
                }
            };

            static bool _init()
            {
                ReplaceFunction("\x40\x57\x48\x83\xEC\x50\x48\x8B\xF9\x48\x8B\x89\x40\x02", "xxxxxxxxxxxxxx", _draw, true);
                return true;
            }

            static inline bool _doInit = _init();
        };

		class __declspec(dllexport) SECTOR_MASK
        {
            public:
            static inline auto draw = FindSymbol<void (*)(char* MASK)>("\x40\x55\x48\x83\xEC\x50\x48\x8B\xE9\x48\x8B\x89\x40\x01", "xxxxxxxxxxxxxx");

            private:
            static void _draw(char* MASK)
            {
                if (!YI::SEQUENCE::CAN_DRAW && !MENU::isRunning())
                    return;


                auto _fetchSprite = *reinterpret_cast<char**>(MASK + 0x0140);
                auto _instanceMain = *reinterpret_cast<char**>(MASK + 0x0020);

                if (_fetchSprite)
                {
                    auto _fetchAspect = *reinterpret_cast<int*>(_fetchSprite + 0x024C);
                    auto _applyAspect = _fetchAspect == 0x00 ? 0x00 : (_fetchAspect > 0x00 ? YI::SEQUENCE::DRAW_OFFSET : YI::SEQUENCE::DRAW_OFFSET * -1);

                    auto _activeX = YI::SEQUENCE::GetActiveX(_fetchSprite + 0x20) + *reinterpret_cast<int*>(_fetchSprite + 0x01C0) + _applyAspect;
                    auto _activeY = YI::SEQUENCE::GetActiveY(_fetchSprite + 0x20) + *reinterpret_cast<int*>(_fetchSprite + 0x01C4);

                    *reinterpret_cast<short*>(MASK + 0x002C) += _activeX;
                    *reinterpret_cast<short*>(MASK + 0x002E) += _activeY;

                    reinterpret_cast<void(*)(char*)>(*reinterpret_cast<char**>(_instanceMain + 0x08))(MASK + 0x0020);
                }
            };

            static bool _init()
            {
                ReplaceFunction("\x40\x55\x48\x83\xEC\x50\x48\x8B\xE9\x48\x8B\x89\x40\x01", "xxxxxxxxxxxxxx", _draw, true);
                return true;
            }

            static inline bool _doInit = _init();
        };
	}
}