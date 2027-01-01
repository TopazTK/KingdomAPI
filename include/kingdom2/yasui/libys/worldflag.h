#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		struct __declspec(dllexport) WORLDFLAG
		{
			struct  __declspec(dllexport) SAVERAM
			{
				public:
				char Flag[0x20];
				char Update[0xFF];
				char UpdateNum;
			};
		};
	}
} 