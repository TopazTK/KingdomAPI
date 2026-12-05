#pragma once

#include <module_mgr.h>

extern "C"
{
	class __declspec(dllexport) FIELD
	{
	public:
		static inline auto CreateThread = FindSymbol<void(*)(int id, int priority, void(*entryFunc)(char*), int stack_size)>("\x40\x53\x48\x83\xEC\x20\x0F\xB6\xD9\xE8\x00\x00\x00\x00\x84\xC0", "xxxxxxxxxx????xx", 0xA2);
		// static inline auto TaskManager = FindSymbol<char*>(reinterpret_cast<char*>(CreateThread), 0x28);
	};
}