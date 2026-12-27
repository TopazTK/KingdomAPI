#pragma once

#include <module_mgr.h>

#include <kingdom2/ishi/sequence.h>
#include <kingdom2/harata/libdk/sprite.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) COMMAND_DRAW
		{
			public:
			static inline auto s_commanddraw = FindSymbol<char**>("\x40\x56\x48\x83\xEC\x50\x48\x8B\x05\x00\x00\x00\x00\x48\x8B\xF1\x48\x85\xC0\x74\x0D\x48\x89\x88\x98\x03\x00\x00\x48\x83\xC4\x50\x5E\xC3\x48\x89\x5C\x24\x60\x48\x89\x6C\x24\x68\x48\x89\x7C\x24\x70\x4C\x89\x74\x24\x48\x4C\x89\x7C\x24\x40\xE8", "xxxxxxxxx????xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x06);
		};

		class __declspec(dllexport) COMMAND_ONE
		{
			public:
			static inline auto draw = FindSymbol<void(*)(char* Command)>("\x40\x57\x48\x83\xEC\x20\x33\xC0\x48\x8B\xF9\x89\x44\x24\x30\x89", "xxxxxxxxxxxxxxxx");

		    private:
            static void _draw(char* Command)
            {
                if (!YI::SEQUENCE::CAN_DRAW && !MENU::isRunning())
                    return;

                dk::Sprite::draw(Command);
                dk::SpriteMessage::drawMessage(Command);

                if (*reinterpret_cast<int*>(Command + 0x03C0) > 1)
                {
                    auto _applyAspect = (YI::SEQUENCE::DRAW_OFFSET * -1);

                    *reinterpret_cast<int*>(Command + 0x018C + 0x0220) = YI::SEQUENCE::GetActiveX(Command + 0x0020) + *reinterpret_cast<int*>(Command + 0x01C0) + YI::SEQUENCE::GetParamX(Command + 0x0020) + _applyAspect;
                    *reinterpret_cast<int*>(Command + 0x0190 + 0x0220) = YI::SEQUENCE::GetActiveY(Command + 0x0020) + *reinterpret_cast<int*>(Command + 0x01C4) + YI::SEQUENCE::GetParamY(Command + 0x0020);

                    YI::SEQUENCE::Draw(Command + 0x0220);
                }
            }

            static bool _init()
            {
                ReplaceFunction("\x40\x57\x48\x83\xEC\x20\x33\xC0\x48\x8B\xF9\x89\x44\x24\x30\x89", "xxxxxxxxxxxxxxxx", _draw);
                return true;
            }

            static inline bool _doInit = _init();
		};
	}
}