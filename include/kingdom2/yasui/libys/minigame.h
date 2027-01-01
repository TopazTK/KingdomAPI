#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		struct __declspec(dllexport) MINIGAME
		{
			public:
			struct __declspec(dllexport) SRAM
			{
				char Score[0x200];
				char HelpFlag[0x10];
			};
		};
	}
}