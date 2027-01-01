#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) MATH
		{
			public:
			static inline auto FixRadian = FindSymbol<float (*)(float input)>("\x48\x83\xEC\x38\x0F\x57\xC9\x0F\x29\x74\x24\x20\x0F\x28\xD0\x0F", "xxxxxxxxxxxxxxxx");
		};
	}
}