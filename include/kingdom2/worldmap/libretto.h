#pragma once

#include <module_mgr.h>

#include <kingdom2/common/saveram.h>
#include <kingdom2/yasui/libys/file.h>
#include <kingdom2/yasui/libys/cachebuff.h>

extern "C"
{
	namespace worldmap
	{
		class __declspec(dllexport) Libretto
		{
			public:
			static void _newFlush(char* libretto)
			{
				auto _fetchId = *reinterpret_cast<int*>(libretto);
				auto _fetchConfig = *reinterpret_cast<short*>(SAVERAM::SaveRam + 0x41A6);

				string _constructPath = _fetchConfig & 0x0004 ? "libretto/jp/wm%d.bar" :
									   (_fetchConfig & 0x0008 ? "libretto/es/wm%d.bar" :
									   (_fetchConfig & 0x0010 ? "libretto/de/wm%d.bar" :
									   (_fetchConfig & 0x0020 ? "libretto/bg/wm%d.bar" : "libretto/us/wm%d.bar")));

				sprintf(libretto + 0x74, _constructPath.c_str(), _fetchId);

				if (!YS::FILE::GetSize(libretto + 0x74))
					sprintf(libretto + 0x74, "libretto/us/wm%d.bar", _fetchId);

				YS::CACHE_BUFF::ReadRequestSub(libretto + 0x74, -200, 0x00);
				YS::CACHE_BUFF::Flush(nullptr);
			}

			static inline auto parse = FindSymbol<void(*)(char* libretto, int code)>("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x55\x57\x41\x56\x48\x8B\xEC\x48\x83\xEC\x60\x48\x8B\x41", "xxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto flush = FindSymbol<void(*)(char* libretto)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xF9\xE8\x00\x00\x00\x00\x85\xC0\x74\x0E\xE8\x00\x00\x00\x00\x83\xF8\x07\x74\x04\x32\xC0\xEB\x02\xB0\x01\x44\x8B\x0F\x48\x8D\x0D\x00\x00\x00\x00", "xxxxxxxxxxxxxx????xxxxx????xxxxxxxxxxxxxxxxx????");

			private:
			static bool _init()
			{
				// === Patches the inlined [worldmap::Libretto::flush] at [worldmap::Libretto::parse + 0x12E] to use the function instead. === //

				auto _fetchParsePtr = reinterpret_cast<char*>(parse);
				auto _fetchFlushPtr = reinterpret_cast<char*>(flush);

				memset(_fetchParsePtr + 0x12E, 0x90, 0x5D);

				// mov rcx, rsi
				*reinterpret_cast<int*>(_fetchParsePtr + 0x12E) = 0x00CE8B48;

				// call [worldmap::Libretto::flush]
				*(_fetchParsePtr + 0x131) = 0xE8;
				*reinterpret_cast<int*>(_fetchParsePtr + 0x132) = _fetchFlushPtr - (_fetchParsePtr + 0x136);

				// jmp [worldMap::Libretto::parse + 0x062C]
				*(_fetchParsePtr + 0x136) = 0xE9;
				*reinterpret_cast<int*>(_fetchParsePtr + 0x137) = (_fetchParsePtr + 0x62C) - (_fetchParsePtr + 0x13B);

				// ============================================================================================================================ //

				ReplaceFunction("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xF9\xE8\x00\x00\x00\x00\x85\xC0\x74\x0E\xE8\x00\x00\x00\x00\x83\xF8\x07\x74\x04\x32\xC0\xEB\x02\xB0\x01\x44\x8B\x0F\x48\x8D\x0D\x00\x00\x00\x00", "xxxxxxxxxxxxxx????xxxxx????xxxxxxxxxxxxxxxxx????", _newFlush);

				return true;
			}

			static inline bool _doInit = _init();
		};
	}
}