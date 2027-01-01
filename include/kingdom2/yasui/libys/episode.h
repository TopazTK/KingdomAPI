#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		struct __declspec(dllexport) EPISODE
		{
			struct  __declspec(dllexport) SAVERAM
			{
			public:
				char Flag[0x10];
				char NewFlag[0x10];
			};
		};
	}
}