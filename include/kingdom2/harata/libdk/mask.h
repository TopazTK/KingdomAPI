#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace dk
	{
		class __declspec(dllexport) CIRCLE_MASK
        {
        	public:
            static inline auto draw = FindSymbol<void (*)(char* MASK)>("\x40\x57\x48\x83\xEC\x50\x48\x8B\xF9\x48\x8B\x89\x40\x02", "xxxxxxxxxxxxxx");
        };
		
		class __declspec(dllexport) SECTOR_MASK
        {
            public:
            static inline auto draw = FindSymbol<void (*)(char* MASK)>("\x40\x55\x48\x83\xEC\x50\x48\x8B\xE9\x48\x8B\x89\x40\x01", "xxxxxxxxxxxxxx");
        };
	}
}