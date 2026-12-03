#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) MenuCursor
		{
		public:
			static inline auto SetPri = FindSymbol<void (*)(int pri, int no)>("\x44\x8B\xC9\x85\xD2\x79\x34\x33\xD2\x39\x15", "xxxxxxxxxxx");
			static inline auto DeleteAll = FindSymbol<void (*)()>("\x40\x53\x48\x83\xEC\x20\x33\xDB\x39\x1D\x00\x00\x00\x00\x7E\x79", "xxxxxxxxxx????xx");
			static inline auto isExist = FindSymbol<bool (*)(int no)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\x15\x00\x00\x00\x00\x48\x63\xD9", "xxxxxxxxx????xxx");
			static inline auto SetParent = FindSymbol<void (*)(int no, char* parent)>("\x40\x53\x48\x83\xEC\x20\x48\x63\xC1\x48\x69\xD8\xF8\x01\x00\x00", "xxxxxxxxxxxxxxxx");
			static inline auto Init = FetchFunctionFromCall<void (*)(char* alloc, int max)>("\x40\x53\x48\x83\xEC\x20\xB9\x00\x00\x10\x00\xE8", "xxxxxxxxxxxx", 0x44);
			static inline auto Create = FindSymbol<void (*)(int no, int s_unit, int i_unit, char* layout, int loop, short hist)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x40\x4C\x63\xF1\x49\x8B\xF9\x49\x8B\xC9", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto Exit = FindSymbol<void (*)()>("\x40\x55\x48\x83\xEC\x20\x33\xED\x48\x89\x5C\x24\x30\x8B\xDD\x39", "xxxxxxxxxxxxxxxx");
		};
	}
}