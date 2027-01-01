#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) SACRIFICE
		{
			public:
			static inline auto GetFormStatus = FindSymbol<int(*)(int form)>("\x40\x56\x57\x41\x56\x48\x83\xEC\x20\x8B\xF9\x45\x33\xF6\x33\xF6", "xxxxxxxxxxxxxxxx");			
			static inline auto GetCommandStatus = FindSymbol<int(*)(char* command_elem)>("\x40\x53\x57\x41\x56\x48\x83\xEC\x30\x0F\xB7\x41\x02\x66\x83\xF8", "xxxxxxxxxxxxxxxx");
			static inline auto StartPart = FindSymbol<void(*)(int part, float time)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x30\x0F\x29\x74\x24\x20\x8B\xF9\x0F\x28\xF1\xE8", "xxxxxxxxxxxxxxxxxxxxx");
			static inline auto End = FindSymbol<void(*)()>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x81\xEC\x80\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto Init = FindSymbol<void(*)()>("\x0F\x57\xC0\xF3\x0F\x7F\x05\x00\x00\x00\x00\xE9", "xxxxxxx????x", 0x0B);
		};
	}
}