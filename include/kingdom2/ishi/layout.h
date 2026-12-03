#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YI
	{
		class __declspec(dllexport) LAYOUT
		{
			public:
			static inline auto NEW = FetchFunctionFromCall<void (*)(char* layout)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x33\xFF\x48\x8D\x05\x00\x00\x00\x00\x89\x79\x10\x48\x8B\xD9\x48\x89\x01\x33\xD2\x89\x79\x20\x41\xB8\xF0\x00\x00\x00", "xxxxxxxxxxxxxxx????xxxxxxxxxxxxxxxxxxxx", 0x4B);

			static inline auto Draw = FindSymbol<void (*)(char* layout)>("\x40\x57\x48\x83\xEC\x30\x8B\x41\x64\x48\x8B\xF9\x83\xC0\xFE\x83", "xxxxxxxxxxxxxxxx");
			static inline auto GetSequenceUnit = FindSymbol<char*(*)(char* layout, int no)>("\x48\x8B\x41\x30\x48\x63\xD2\x8B\x04\x90\x48\x03\x41\x10\xC3", "xxxxxxxxxxxxxxx");
		};
	}
}