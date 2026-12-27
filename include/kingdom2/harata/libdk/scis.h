#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk 
	{
		class __declspec(dllexport) Scis 
		{
			public:
			static inline auto setScis = FindSymbol<void (*)(char* scissor, short x, short y, short width, short height)>("\x66\x89\x54\x24\x08\x66\xFF\xCA\x66\x44\x89\x44\x24\x0C\x66\x41", "xxxxxxxxxxxxxxxx");

		    private:
            static void _setScis(char* scissor, short x, short y, short width, short height)
            {
                auto _applyAspect = (YI::SEQUENCE::DRAW_OFFSET * -1) + 85;

                long long _calcScis = 0x00;

                _calcScis |= (static_cast<long long>(x + (YI::SEQUENCE::DRAW_OFFSET > 85 ? _applyAspect : 0x00)) & 0x000000000000FFFF);
                _calcScis |= (static_cast<long long>(width + (x + _applyAspect) - 1) & 0x000000000000FFFF) << 16;
                _calcScis |= (static_cast<long long>(y) & 0x000000000000FFFF) << 32;
                _calcScis |= (static_cast<long long>(height + y - 1) & 0x000000000000FFFF) << 48;

                *reinterpret_cast<long long*>(scissor + 0x10) = _calcScis;
            }

            static bool _init()
            {
                ReplaceFunction("\x66\x89\x54\x24\x08\x66\xFF\xCA\x66\x44\x89\x44\x24\x0C\x66\x41", "xxxxxxxxxxxxxxxx", _setScis);
                return true;
            }

            static inline bool _doInit = _init();
		};
	}
}