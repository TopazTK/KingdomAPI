#pragma once

#include <module_mgr.h>

extern "C"
{
	class __declspec(dllexport) FIELD
	{
		public:
		static inline auto CreateThread = FindSymbol<void(*)(int id, int priority, void(*entryFunc)(char*), int stack_size)>("\x40\x53\x48\x83\xEC\x20\x0F\xB6\xD9\xE8\x00\x00\x00\x00\x84\xC0", "xxxxxxxxxx????xx", 0xA2);
		static inline auto task_manager = FindSymbol<char**>("\x40\x57\x48\x83\xEC\x20\x48\x8B\xF9\x48\x89\x5C\x24\x30\x48\x8B\x49\x48\x0F\xB6\x51\x01\x83\xEA", "xxxxxxxxxxxxxxxxxxxxxxxx", 0x7E);
	};
}