#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) Select
		{
			public:
			static inline auto NEW = FindSymbol<void(*)(char* select, short max, bool loop)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x33\xED\x66\x89\x51\x10\x44\x88\x41\x24\x48\x8B", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto Alloc = FetchFunctionFromCall<char* (*)(int size)>("\x48\x89\x6C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x40\xBF\x05\x00\x00\x00\xBA\x03\x00\x00\x00\x8B\xCF", "xxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x23);
			static inline auto select = FindSymbol<int(*)(char* select)>("\x40\x55\x53\x48\x8D\x6C\x24\xB1\x48\x81\xEC\x98\x00\x00\x00\x48", "xxxxxxxxxxxxxxxx");
			static inline auto isLoop = FindSymbol<bool(*)(char* select, int no)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x48\x8B\xF9\x48\x63\xDA\x48\x8B\x49\x28\x48\x8D\x34\xDD\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto SetCurrent = FindSymbol<void(*)(char* select, int pos, bool isSet, int num, int next)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x48\x8B\xD9\x66\x89\x11\x0F\xB7\x49\x04", "xxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto SetSelectTop = FindSymbol<int(*)(char* select, int pos)>("\x4C\x8B\xC9\x66\x89\x51\x12\x4C\x8D\x41\x12\x0F\xB7\xCA\x41\x80\x79\x25\x00", "xxxxxxxxxxxxxxxxxxx");
			static inline auto SetItem = FindSymbol<void(*)(char* select, int pos, int s_unit, int i_unit, char* layout, int message, short* seq_n, short* seq_a)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x40\x48\x8B\x9C\x24\x80\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto GetItemPtr = FindSymbol<char*(*)(char* select, int pos)>("\x48\x8B\x41\x28\x48\x63\xD2\x48\x8B\x04\xD0\xC3", "xxxxxxxxxxxx");
			static inline auto GetSelectPos = FindSymbol<int(*)(char* select)>("\x0F\xB7\x51\x16\x0F\xBF\x41\x12\x0F\xBF\x09\x03\xC1\x66\x85\xD2\x74\x08\x0F\xBF\xCA\x99\xF7\xF9\x8B\xC2\xC3", "xxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto DelAll = FindSymbol<void(*)(char* select)>("\x45\x33\xD2\x45\x8B\xC2\x66\x44\x3B\x51\x04\x0F\x8D\x7C\x00\x00", "xxxxxxxxxxxxxxxx");
			static inline auto SetExOffset = FindSymbol<void(*)(char* select, int pos, int x, int y)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x48\x8B\x41\x28", "xxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto SetPageMode = FindSymbol<void(*)(char* select, int mode)>("\x44\x8B\x41\x40\x41\x8B\xC0\x25\xFF\xCF\xFF\xFF\x88\x51\x27\x41", "xxxxxxxxxxxxxxxx");
			static inline auto SetSelectMax = FindSymbol<void(*)(char* select, int max)>("\x85\xD2\x79\x09\x0F\xB7\x41\x04\x66\x89\x41\x16\xC3\x66\x89\x51", "xxxxxxxxxxxxxxxx");
			static inline auto Loop = FindSymbol<void(*)(char* select)>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x57\x48\x83\xEC\x20\x48\x8B\xD9", "xxxxxxxxxxxxxxxxxx");
			static inline auto isExist = FetchFunctionFromCall<bool (*)(char* select)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xF9\x48\x8B\x0D\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xBA\x01\x00\x00\x00\x48\x8B\xCF\xE8\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xB9\xF6\x2E\x00\x00", "xxxxxxxxxxxxxxxx????x????xxxxxxxxx????x????xxxxx", 0x56);
			static inline auto Leave = FindSymbol<void (*)(char* select)>("\x40\x57\x48\x83\xEC\x20\x48\x8B\xF9\xE8\x00\x00\x00\x00\x84\xC0\x74\x65\x48\x89\x6C\x24\x38", "xxxxxxxxxx????xxxxxxxxx");
			static inline auto SetAllSeq = FindSymbol<void (*)(char* select, bool idx0, int num, bool idx1, int next)>("\x44\x88\x4C\x24\x20\x53\x55\x41\x54\x41\x55\x48\x83\xEC\x28", "xxxxxxxxxxxxxxx");
			static inline auto SetSeqNum = FindSymbol<void (*)(char* select, int pos, bool active, bool idx0, int num, bool idx1, int next)>("\x40\x57\x48\x83\xEC\x20\x48\x63\xC2\x48\x8D\x14\xC5\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxx");
			static inline auto Init = FetchFunctionFromCall<void (*)(char* select)>("\x40\x53\x48\x83\xEC\x20\xB9\x00\x00\x10\x00\xE8", "xxxxxxxxxxxx", 0x2F);
			static inline auto Dispose = FetchFunctionFromCall<void (*)(char* select)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xD9\x48\x8B\x89\x48\x03\x00\x00", "xxxxxxxxxxxxxxxxxxxx", 0x5F);
			static inline auto Free = FetchFunctionFromCall<void (*)(char* alloc)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xD9\x48\x8B\x89\x48\x03\x00\x00", "xxxxxxxxxxxxxxxxxxxx", 0x67);
			static inline auto End = FindSymbol<void (*)()>("\x48\x83\xEC\x28\xE8\x00\x00\x00\x00\x84\xC0\x74\x05\xE8\x00\x00\x00\x00\x0F\xB6\x05\x00\x00\x00\x00\x84\xC0\x74\x0D\xFE\xC8\x88\x05", "xxxxx????xxxxx????xxx????xxxxxxxx");
		
			static short GetCurrent(char* select)
			{
				return *reinterpret_cast<short*>(select);
			}

			static char* GetCurrentItemPtr(char* select)
			{
				auto _fetchIndex = GetCurrent(select);
				auto _fetchPointer = *reinterpret_cast<char**>(select + 0x28);

				return *reinterpret_cast<char**>(_fetchPointer + _fetchIndex * 0x08);
			}

			static int GetItemMax(char* select)
			{
				return *reinterpret_cast<short*>(select + 0x04);
			}

			static void SetMoveKey(char* select, uint16_t up, uint16_t down, uint16_t left, uint16_t right)
			{
				*reinterpret_cast<uint16_t*>(select + 0x0C) = right;
				*reinterpret_cast<uint16_t*>(select + 0x0A) = left;
				*reinterpret_cast<uint16_t*>(select + 0x06) = up;
				*reinterpret_cast<uint16_t*>(select + 0x08) = down;
			}

			static bool isCursorMove(char* select)
			{
				short _fetchPrevious = -1;
				auto _fetchCurrent = *reinterpret_cast<short*>(select + 0x02);

				if (_fetchCurrent < 0x00)
					return false;

				if (*reinterpret_cast<short*>(select + 0x16) < 0x00)
					_fetchPrevious = (*reinterpret_cast<short*>(select) + *reinterpret_cast<short*>(select + 0x12)) % *reinterpret_cast<short*>(select + 0x16);

				else
					_fetchPrevious = *reinterpret_cast<short*>(select) + *reinterpret_cast<short*>(select + 0x12);

				return _fetchPrevious != _fetchCurrent;
			}
		};
	}
}