#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace Tz
	{
		class __declspec(dllexport) LightCur
		{
		public:
			static inline auto NEW = FetchFunctionFromCall<void (*)(char* lightcur)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x33\xFF\x48\x8D\x05\x00\x00\x00\x00\x89\x79\x10\x48\x8B\xD9\x48\x89\x01\x33\xD2\x89\x79\x20\x41\xB8\xF0\x00\x00\x00", "xxxxxxxxxxxxxxx????xxxxxxxxxxxxxxxxxxxx", 0x5E);
			static inline auto setParent = FindSymbol<void (*)(char* lightcur, char* parent)>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x20\x48\x8B\xFA\x48\x8B\xD9\xE8\x00\x00\x00\x00\x48\x39\xBB\xE0\x01\x00\x00", "xxxxxxxxxxxxxxxxx????xxxxxxx");
			static inline auto Create = FindSymbol<void (*)(char* lightcur, int pri, int s_unit, int i_unit, char* layout, short* seq, int group, int offset16x9)>("\x48\x89\x6C\x24\x08\x48\x89\x74\x24\x10\x48\x89\x7C\x24\x18\x41\x56\x48\x83\xEC\x40\x41\x8B\xF1", "xxxxxxxxxxxxxxxxxxxxxxxx");

			/*
				static void FadeOut(char* lightcur)
				{
					if (dk::Obj2D::isExist(lightcur))
					{
						auto _fetchValue = *reinterpret_cast<int*>(lightcur + 0x01FA);

						if (*reinterpret_cast<int*>(lightcur + 0x01D4) != _fetchValue)
						{
							auto _fetchFunction = *reinterpret_cast<char**>(*reinterpret_cast<char**>(lightcur) + 0x20);
							reinterpret_cast<void(*)(char*)>(_fetchFunction)(lightcur);
						}
					}
				};

				static void Leave(char* lightcur)
				{
					if (dk::Obj2D::isExist(lightcur))
					{
						auto _fetchFunction = *reinterpret_cast<char**>(*reinterpret_cast<char**>(lightcur) + 0x20);
						reinterpret_cast<void(*)(char*)>(_fetchFunction)(lightcur);
					}
				};
			*/
		};
	}
}