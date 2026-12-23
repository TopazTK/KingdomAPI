#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace ryj
	{
		class __declspec(dllexport) PAX
		{
			private:
			static void _doInit(char* PAX, char* Data)
			{
				*reinterpret_cast<char**>(PAX) = Data;
				*reinterpret_cast<char**>(PAX + 0x08) = Data + 0x10;

				*reinterpret_cast<char**>(PAX + 0x10) = Data + *reinterpret_cast<int*>(Data + 0x0C);

				if (!*reinterpret_cast<char**>(PAX + 0x28))
				{
					*reinterpret_cast<int*>(*reinterpret_cast<char**>(ryj::PAX::PaxList) + 0x28) = PC::CONVERTER::POINTER_TO_INTPTR(PAX);
					*reinterpret_cast<int*>(ryj::PAX::PaxList + 0x28) = PC::CONVERTER::POINTER_TO_INTPTR(PAX);

					*reinterpret_cast<int*>(PAX + 0x28) = PC::CONVERTER::POINTER_TO_INTPTR(0x00);

					*reinterpret_cast<char**>(ryj::PAX::PaxList) = PAX;
				}
			}

			public:			
			static inline auto start = FindSymbol<char* (*)(char* pax, int EffectID, int Flags, int Type, int Priority, char* Object)>("\x40\x56\x41\x57\x48\x83\xEC\x58\x48\x8B\x01\x48\x8B\xF1\x45\x33\xFF\x48\x63\x48\x08\x85\xC9\x0F\x8E", "xxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto start_raw = FindSymbol<char*(*)(char* pax, int EffectID, int Flags, int Type, int Priority)>("\x48\x83\xEC\x38\x4C\x8D\x91\x80\x00\x00\x00\x49\x83\x3A\x00\x75\x07\x33\xC0\x48\x83\xC4\x38\xC3\x48\x8B\x44\x24\x60", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
			static inline auto PaxList = FindSymbol<char*>("\x40\x53\x48\x83\xEC\x20\x4C\x8B\x02\x48\x8B\xD9\x4C\x89\x01\x49\x8D\x40\x10\x48\x89\x41\x08\x48\x83\xC1\x10\x49\x63\x50\x0C\x49\x03\xD0\xE8\x00\x00\x00\x00\x48\x83\x3D\x00\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxx????x", 0x28);

			static inline auto Init = &_doInit;
		};
	}
}