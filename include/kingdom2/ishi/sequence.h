#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YI
	{
		class __declspec(dllexport) SEQUENCE
		{
			public:
			static inline auto NEW = FetchFunctionFromCall<void(*)(char* SEQUENCE)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x56\x41\x57\x48\x83\xEC\x20\xE8\x00\x00\x00\x00\x48\x8B", "xxxxxxxxxxxxxxxxxxxxxxxxx????xx", 0x167);
			static inline auto Dispose = FetchFunctionFromCall<void(*)(char* SEQUENCE)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x8B\xEA\x48\x8D\xB9\x90\x0D\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxx", 0x3A);
			static inline auto Init = FetchFunctionFromCall<void(*)(char* SEQUENCE, char* seqd, char* image)>("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x40\x48\x8B\xF9\x8B\xF2\x48\x83\xC1\x38\xE8\x00\x00\x00\x00\x84\xC0\x00\x00\x39\xB7\xAC\x0D\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxx????xx??xxxxxx", 0xD9);
			static inline auto SetNumber = FetchFunctionFromCall<void(*)(char* SEQUENCE, int no)>("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x40\x48\x8B\xF9\x8B\xF2\x48\x83\xC1\x38\xE8\x00\x00\x00\x00\x84\xC0\x00\x00\x39\xB7\xAC\x0D\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxx????xx??xxxxxx", 0xE6);
			static inline auto Control = FindSymbol<void(*)(char* SEQUENCE)>("\x40\x53\x48\x83\xEC\x20\xF3\x0F\x10\x0D\x00\x00\x00\x00\x48\x8B\xD9\xF3\x0F\x59\x49\x68\x0F\x28\xC1\xF3\x0F\x58\x81\x44\x01\x00\x00\xF3\x0F\x11\x81\x44\x01\x00\x00\x8B\x89\x40\x01\x00\x00\x83\xE9\x01\x0F\x84\xA5\x00\x00\x00\x83\xF9\x01\x0F\x85\xD1", "xxxxxxxxxx????xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto Draw = FindSymbol<void(*)(char* SEQUENCE)>("\x4C\x8B\xDC\x53\x48\x81\xEC\xD0\x00\x00\x00\x83\xB9\x40\x01\x00\x00\x00\x48\x8B\xD9", "xxxxxxxxxxxxxxxxxxxxx");
			static inline auto GetParamCr = FetchFunctionFromCall<int(*)(char* SEQUENCE)>("\x48\x89\x5C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x40\x48\x8B\xF9\x8B\xF2\x48\x83\xC1\x38\xE8\x00\x00\x00\x00\x84\xC0\x00\x00\x39\xB7\xAC\x0D\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxx????xx??xxxxxx", 0x104);
			static inline auto SetScaleX = FindSymbol<void(*)(char* SEQUENCE, float scaleX)>("\xF3\x0F\x10\x81\x78\x01\x00\x00\xF3\x0F\x10\x15\x00\x00\x00\x00\x0F\x2E\xC2\xF3\x0F\x11\x89\x7C\x01\x00\x00", "xxxxxxxxxxxx????xxxxxxxxxxx");
			static inline auto SetScaleY = reinterpret_cast<void(*)(char* SEQUENCE, float scaleY)>(reinterpret_cast<char*>(YI::SEQUENCE::SetScaleX) + 0x60);
			static inline auto GetActiveRGBA = FetchFunctionFromCall<int(*)(char* SEQUENCE)>("\x40\x56\x48\x81\xEC\xF0\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\xD0\x00\x00\x00\x48\x8B\xF1\x48\x8B\x89", "xxxxxxxxxxxx????xxxxxxxxxxxxxxxxx", 0xD9);
			static inline auto SetColorRate = FindSymbol<void(*)(char* SEQUENCE, float r, float g, float b, float a)>("\xF3\x0F\x10\x05\x00\x00\x49\x00\x48\x8B\xD1\x0F\x2E\xC8\xF3\x0F", "xxxx??xxxxxxxxxx");

			static inline auto SetNumberForce = reinterpret_cast<void(*)(char* SEQUENCE, int no)>(reinterpret_cast<char*>(YI::SEQUENCE::SetNumber) + 0x30);
			static inline auto GetParamEx = reinterpret_cast<int(*)(char* SEQUENCE)>(reinterpret_cast<char*>(YI::SEQUENCE::GetParamCr) + 0x20);
			static inline auto GetParamSize = reinterpret_cast<int(*)(char* SEQUENCE)>(reinterpret_cast<char*>(YI::SEQUENCE::GetParamEx) + 0x20);
			static inline auto GetParamX = reinterpret_cast<int(*)(char* SEQUENCE)>(reinterpret_cast<char*>(YI::SEQUENCE::GetParamEx) + 0x40);
			static inline auto GetParamY = reinterpret_cast<int(*)(char* SEQUENCE)>(reinterpret_cast<char*>(YI::SEQUENCE::GetParamEx) + 0x60);
			static inline auto GetActiveX = reinterpret_cast<int(*)(char* SEQUENCE)>(reinterpret_cast<char*>(YI::SEQUENCE::GetParamEx) - 0x250);
			static inline auto GetActiveY = reinterpret_cast<int(*)(char* SEQUENCE)>(reinterpret_cast<char*>(YI::SEQUENCE::GetActiveX) + 0x80);
		};
	}
}