#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace kn
	{
		class __declspec(dllexport) FVector
		{
		    public:
			static inline auto Init = FindSymbol<int*(*)(int* _firstPtr, int* _secondPtr)>("\x48\x3B\xCA\x74\x16\x8B\x02\x89\x01", "xxxxxxxxx");
			static inline auto equals = FindSymbol<void(*)(float* _firstPtr, float* _secondPtr)>("\x48\x3B\xCA\x74\x16\x8B\x02\x89\x01\x8B\x42\x04\x89\x41\x04\x8B", "xxxxxxxxxxxxxxxx");
		};
	}
}