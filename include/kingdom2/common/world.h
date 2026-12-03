#pragma once

#include <module_mgr.h>

extern "C"
{
	class __declspec(dllexport) WORLD
	{
		public:
		static inline auto GetName = FetchFunctionFromCall<char*(*)(int world)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x8B\xD1\x83\xEA\x64\x74", "xxxxxxxxxxxxxxxx", 0x1B);
	};
}