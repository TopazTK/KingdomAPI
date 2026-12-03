#pragma once 

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) Layout
		{
			public:
			static inline auto VTABLE_LAYOUT = FetchRelativePointer<char**>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xD9\x48\x8D\x05\x00\x00\x00\x00\x48\x89\x01\x33\xC9", "xxxxxxxxxxxxxxxx????xxxxx", 0x4B);

			static inline auto create = FindSymbol<void(*)(char* layout, int pri, char* lad, char* imz, int num, int group)>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x48\x83\xEC\x20\x49\x8B\xF0\x49\x8B\xF9", "xxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto SetImageCache = FindSymbol<void(*)(char* layout)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x8B\x71\x40\x33\xDB\x48\x8B\xF9\x85", "xxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto Alloc = FetchFunctionFromCall<char*(*)(int size)>("\x40\x57\x48\x83\xEC\x40\xB9\xF8\x00\x00\x00\xE8", "xxxxxxxxxxxx", 0x0B);

			/*
				static void _Layout(char* layout)
				{
					*reinterpret_cast<char***>(layout) = Tz::Layout::VTABLE_LAYOUT;

					YI::IMAGE_FREEZE::_IMAGE_FREEZE(layout + 0x20);
					YI::LAYOUT::_LAYOUT(layout + 0x50);
				}

				static void setNextNum(char* layout, int num)
				{
					*reinterpret_cast<uint32_t*>(layout + 0xE4) = num;
				}

				static void setNum(char* layout, int num, int next)
				{
					*reinterpret_cast<uint32_t*>(layout + 0xE0) = 0x20;
					*reinterpret_cast<uint32_t*>(layout + 0xEC) = 0x20;

					*reinterpret_cast<uint32_t*>(layout + 0xE4) = UINT32_MAX;
				}

				static int getNum(char* layout)
				{
					return *reinterpret_cast<uint32_t*>(layout + 0xE0);
				}
			*/
		};
	}
}