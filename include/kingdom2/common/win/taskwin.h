#pragma once

#include <module_mgr.h>

extern "C"
{
	class __declspec(dllexport) TASK
	{
		public:
		static inline auto sleep = FindSymbol<void(*)(char* task, int wait)>("\x85\xC9\x0F\x84\x93\x01\x00\x00\x41\x56\x48\x83\xEC\x70\x48\x8B", "xxxxxxxxxxxxxxxx", 0x169);
	};

	class __declspec(dllexport) TASK_MANAGER
	{
		public:
		static inline auto create_thread = FindSymbol<void(*)(char* task_manager, int id, int priority, void(*entry_func)(char*))>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x20\x48\x8B\x01\x41\x8B\xE8", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
		static inline auto is_exist = FindSymbol<bool(*)(char* task_manager, void(*entry_func)(char*))>("\x33\xC0\x48\x85\xC0\x75\x06\x48", "xxxxxxxx");
	};
}