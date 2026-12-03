#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace OvlShop
	{
		class __declspec(dllexport) ItemShop
		{
		    public:
			static inline auto GetFaceFileNmae = FindSymbol<void(*)(int part, char* buff)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xDA\x8B\xF9\x48\x8B\xCB\x48\x8D\x15\x00\x00\x00\x00\xE8\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxx????x????");
		};
	}
}