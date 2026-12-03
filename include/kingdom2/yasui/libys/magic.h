#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) MAGIC
		{
			public:
			struct __declspec(dllexport) MAGIC_TABLE
			{
				char ID;
				char Level;
				char World;
				char PADDING;
				char Filename[32];
				short Item;
				short Command;
				short Motion;
				short Blend;
				short MotionFinish;
				short BlendFinish;
				short MotionAir;
				short BlendAir;
				char Voice;
				char VoiceFinish;
				char VoiceSelf;
				char VoicePadding;
			};

			static inline auto GetTable = FindSymbol<MAGIC_TABLE*(*)(int index)>("\x40\x53\x48\x83\xEC\x20\x4C\x8B\x15\x00\x00\x00\x00\x45\x33\xC9\x41\x8B\xD1", "xxxxxxxxx????xxxxxx");
			static inline auto GetMpDriveStatus = FindSymbol<bool(*)(int index)>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\x48\x63\xC1\x48\x8D\x35", "xxxxxxxxxxxxxxxxxxxx");

			static inline auto MagicInfo = FetchRelativePointer<char*>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x83\xEC\x20\x4C\x8D\x05\x00\x00\x00\x00\xBA\x14\x50\x00\x00\xB9\x01\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxxxxxxxxx", 0x41);
			static inline auto MagicCommands = FetchRelativePointer<char*>("\x40\x53\x48\x83\xEC\x20\x8B\x15\x00\x00\x00\x00\x48\x8B\xD9\x85\xD2\x74\x32\x83\xEA\x01\x74\x1F\x83\xEA\x01\x74\x13\x83\xFA\x01\x75\x37\x33\xD2\xE8\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xEB\x29\xBA\x02\x00\x00\x00\xEB\x1D\x33\xD2\xE8\x00\x00\x00\x00\xE8\x00\x00\x00\x00\xEB\x14\xE8\x00\x00\x00\x00\x33\xD2", "xxxxxxxx????xxxxxxxxxxxxxxxxxxxxxxxxx????x????xxxxxxxxxxxx????x????xxx????xx", 0x64) + 0xB68;
		};
	}
}