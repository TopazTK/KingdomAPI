#pragma once

#include <module_mgr.h>

#include <axa/common/axasound.h>

#include <kingdom2/common/area.h>
#include <kingdom2/common/field.h>
#include <kingdom2/common/win/taskwin.h>

#include <kingdom2/pc/converter.h>

#include <kingdom2/rikeda/pax.h>

#include <kingdom2/ohori/sound.h>

#include <kingdom2/yasui/libys/cachebuff.h>
#include <kingdom2/yasui/libys/file.h>
#include <kingdom2/yasui/libys/friend.h>
#include <kingdom2/yasui/libys/member.h>
#include <kingdom2/yasui/libys/objentry.h>
#include <kingdom2/yasui/libys/sheet.h>
#include <kingdom2/yasui/libys/sora.h>
#include <kingdom2/yasui/libys/weapon.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) WEAPON_ENTRY
		{
			public:
			static inline auto WeaponEntry = FindSymbol<char**>("\x48\x89\x5C\x24\x10\x48\x89\x6C\x24\x18\x48\x89\x74\x24\x20\x57\x48\x83\xEC\x20\x8B\xC2\x48\x89\x0D", "xxxxxxxxxxxxxxxxxxxxxxxxx", 0x16);
			static inline auto Get = FindSymbol<short(*)(int part, short item)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x152);

		};

		class __declspec(dllexport) WEAPON_MSET
		{
			public:
			static inline auto GetFilename = FindSymbol<char* (*)(int part, int hand, char* buff)>("\x48\x83\xEC\x28\x48\x63\xC2\x4C\x63\xC9\x4A\x8D\x14\x48\x48\xC1", "xxxxxxxxxxxxxxxx");
		};

		class __declspec(dllexport) WEAPON
		{
			private:
			static inline char* _voiceMemory = nullptr;
			static inline char* _weaponQueue = nullptr;

			static void _hotswapWeapon(char* task, int part, bool hand_secondary, int item, bool playPax = true)
			{
				// If the function was NOT called by the task manager. This is to ensure that it executes the queue system.
				if (task == nullptr)
				{
					if (!_weaponQueue)
						_weaponQueue = new char[0x200]();

					auto _taskPtr = reinterpret_cast<void(*)(char*)>(&_hotswapWeapon);

					// Loop through the queue system. 
					// Basically, within CHANGE_WEAPON_QUEUE we can have 0x14 commands that the task will iterate through.
					// The task will execute all of them whenever possible.

					for (auto i = 0x00; i <= 0x14; i++)
					{
						// If the code reaches this point, it means the queue is full and we cannot fill it anymore.
						// The code cannot run.
						if (i == 0x14)
							return;

						// Fetch the pointer to the first argument within the queue.
						auto _partPtr = reinterpret_cast<int*>(_weaponQueue + (i * 0x10));

						// If it is empty (PART argument CANNOT be 0x00):
						if (!*_partPtr)
						{
							*_partPtr = part;

							*(_partPtr + 0x01) = hand_secondary;
							*(_partPtr + 0x02) = item;
							*(_partPtr + 0x03) = playPax;

							break;
						}
					}

					// If the ChangeWeapon task does not exist within FIELD::task_manager, make it exist.
					if (!TASK_MANAGER::is_exist(*FIELD::task_manager, _taskPtr))
						FIELD::CreateThread(0, 140000, _taskPtr, 8096);
				}

				// If the function WAS called by a task manager, we get into the fun stuff: 
				else
				{
					// Through the entire queue;
					for (auto _queueIterator = 0x00; _queueIterator < 0x14; _queueIterator++)
					{
						// Fetch the first element of the element within the queue.
						auto _partPtr = reinterpret_cast<int*>(_weaponQueue + (_queueIterator * 0x10));

						// If it is empty, carry on.
						if (!*_partPtr)
							continue;

						// Copy the arguments to the current stack to be processed.
						int _currentStack[0x04];
						memcpy(_currentStack, _partPtr, 0x10);

						bool _wpnParsed = false;

						char* _charPtr = nullptr;
						auto is_hide = false;

						short _wpnBank = 0x00;
						short _wpnPart = 0x00;
						auto _wpnPriority = 0x00;

						auto _wpnHide = false;

						// For every possible slot that *may* or *may not* contain a party member;
						for (auto _charIterator = 0x00; _charIterator <= 0x03; _charIterator++)
						{
							if (_charIterator == 0x03 && _currentStack[0] == 0x01)
								_charPtr = *YS::SORA::Sora;

							// Else, break out. We will parse the character we need another way.
							else if (_charIterator == 0x03)
								break;

							// Fetch the pointer in which the party member is initialized.
							_charPtr = _charIterator == 0x00 ? *YS::SORA::Sora : *reinterpret_cast<char**>(YS::FRIEND::Friend + 0x08 * (_charIterator - 1));

							// If the pointer does not exist, kindly continue.
							if (!_charPtr)
								continue;

							// Fetch the WEAPON_PART variable.
							_wpnPart = *(PC::CONVERTER::INTPTR_TO_POINTER(*reinterpret_cast<int*>(_charPtr + 0x08)) + 0x4C);

							// If the WEAPON_PART parsed matches the WEAPON_PART requested, we have our target party member.
							if (_wpnPart == _currentStack[0])
								break;
						}

						// If we have a hit on the party member;
						if (_charPtr)
						{
							// Fetch the pointers for the weapon and its function space.
							auto _weaponPtr = *reinterpret_cast<char**>(_charPtr + 0x08 * _currentStack[1] + 0x0D60);
							int* _weaponInt = reinterpret_cast<int*>(_weaponPtr);

							// If the int version of the weapon pointer does not exist (this also means the weapon pointer doesn't exist): Continue.
							if (!_weaponInt)
								continue;

							char* _weaponAddr = PC::CONVERTER::INTPTR_TO_POINTER(*_weaponInt);
							char* _weaponAddrPtr = *reinterpret_cast<char**>(_weaponAddr);

							// If the pointers do not exist (Part 2!) or are flat out wrong: Continue.
							if (!_weaponPtr || reinterpret_cast<long long>(_weaponPtr) == -1)
								continue;

							// Fetch the priority and see if it should be hidden or not.
							_wpnPriority = *reinterpret_cast<int*>(_weaponPtr + 0x0C0C);

							_wpnHide = *reinterpret_cast<long long*>(_weaponPtr + 0x0124) & 0x0180 ||
								!(*reinterpret_cast<long long*>(_weaponPtr + 0x06C8) & 0x0044) ||
								*reinterpret_cast<long long*>(_weaponPtr + 0x0120) & 0x0400;

							// Fetch the weapon bank, set to -1 if it is not defined or otherwise can't be accessed.

							auto _wpnBankIntPtr = *reinterpret_cast<int*>(_weaponPtr + 0x0BB0);
							auto _wpnBankPtr = PC::CONVERTER::INTPTR_TO_POINTER(_wpnBankIntPtr);

							// If the weapon bank address exists, get the weapon bank ID.
							if (_wpnBankPtr != 0x00)
								_wpnBank = *reinterpret_cast<short*>(_wpnBankPtr);

							// Else, default to -1.
							else
								_wpnBank = 0xFFFF;

							// Prepare the OBJ for destruction.
							reinterpret_cast<void(*)(char*, int*)>(*reinterpret_cast<char**>(_weaponAddrPtr + 0x48))(_weaponAddr, _weaponInt); // Compresses the VIF packages(?).

							// This essentially reimplements YS::OBJ::destroy(). Why? Why not.
							if ((*reinterpret_cast<long long*>(_weaponPtr + 0x9B8) & 0x40) == 0x00)
							{
								reinterpret_cast<void(*)(char*, int*)>(*reinterpret_cast<char**>(_weaponAddrPtr + 0x30))(_weaponAddr, _weaponInt);
								*reinterpret_cast<long long*>(_weaponPtr + 0x9B8) |= 0x40;
							}

							// Erase the weapon pointer.
							*reinterpret_cast<char**>(_charPtr + 0x08 * _currentStack[1] + 0x0D60) = nullptr;

							// Parse the current weapon part from the parsed character.
							_wpnPart = *(PC::CONVERTER::INTPTR_TO_POINTER(*reinterpret_cast<int*>(_charPtr + 0x08)) + 0x4E);

							// Check if the weapon targeted is Sora's MAIN weapon;
							if (_wpnPart != 0x35 && !_currentStack[1] && *(_charPtr + 0x06CB) & 0x01)
							{
								// Parse Sora's current costume from the objentry, then parse the WEAPON_PART accordingly.
								auto _object = YS::SORA::GetEntryID(0x00);
								_wpnPart = *reinterpret_cast<short*>(YS::OBJENTRY::Get(_object) + 0x4E);
							}
						}

						// Otherwise;
						else
						{
							// Fetch the current object from WEAPON_PART and its priority.
							auto _object = YS::MEMBER::PartToEntryID(_currentStack[0]);
							auto _priority = YS::OBJENTRY::GetFriendPriority(_object);

							// If the priority is larger than 0x096A;
							if (_priority > 0x096A)
							{
								// If it is *specifically* 0x0974, we return as it is not a correct parse.
								if (_priority != 0x0974)
									continue;

								// Otherwise, Weapon Bank is 0x06.
								_wpnBank = 0x06;
							}

							// Otherwise;
							else
							{
								// If it is *smaller* than 0x0969, we return as it is not a correct parse.
								if (_priority <= 0x0969)
									continue;

								// Otherwise, Weapon Bank is 0x05.
								_wpnBank = 0x05;
							}

							// Apply the WEAPON_PART and Priority accordingly. A Party member's priority is always their own + 1.
							_wpnPriority = _priority + 1;
							_wpnPart = *reinterpret_cast<short*>(YS::OBJENTRY::Get(_object) + 0x4E);
						}

						// Destroy all files with the given priority from the CACHE_BUFF.
						YS::CACHE_BUFF::DestroyPriority(_wpnPriority);

						auto _fetchWeaponID = YS::WEAPON_ENTRY::Get(_wpnPart, _currentStack[2]);

						// Request reading the files necessary for the current weapon. 
						// This will wait until the flush is complete.

						YS::OBJENTRY::ReadRequestWeapon(_wpnPart, _currentStack[1], _fetchWeaponID, _wpnPriority, _wpnBank);
						YS::CACHE_BUFF::Flush(task);

						if (!*AREA::IsIn)
							return;

						if (!_wpnHide && _currentStack[3])
						{
							auto _sizeVSB = YS::FILE::GetSize("se/zz00_keyswitch.win32.scd");

							if (_sizeVSB != 0x00)
							{
								if (!_voiceMemory)
								{
									_voiceMemory = (char*)malloc(_sizeVSB);
									YS::FILE::Read("se/zz00_keyswitch.win32.scd", _voiceMemory);
								}

								if (*Axa::AxaSoundManager::StreamCount == 0x0F)
									SOUND::voiceAllStop(true);

								SOUND::voicePlay(_voiceMemory, _sizeVSB, 0x3FAC, 0x00);
							}
						}

						// Get the target weapon's objentry and initialize swap.
						auto _wpnEntry = YS::WEAPON_ENTRY::Get(_wpnPart, _currentStack[2]);
						YS::PARTY::set_weapon(_charPtr, _wpnEntry, _currentStack[1]);

						// Fetch the necessary pointers.

						auto _weaponPtr = *reinterpret_cast<char**>(_charPtr + 0x08 * _currentStack[1] + 0x0D60);
						int* _weaponInt = reinterpret_cast<int*>(_weaponPtr);

						if (_weaponInt == nullptr)
							continue;

						char* _weaponAddr = PC::CONVERTER::INTPTR_TO_POINTER(*_weaponInt);
						char* _weaponAddrPtr = *reinterpret_cast<char**>(_weaponAddr);

						// If the weapon needs to be shown, set the parameter.
						if (!_wpnHide)
							reinterpret_cast<void(*)(char*, int*)>(*reinterpret_cast<char**>(_weaponAddrPtr + 0x88))(_weaponAddr, _weaponInt);

						if (_currentStack[3])
							ryj::PAX::start_raw(*reinterpret_cast<char**>(ryj::PAX::PaxList) - 0x80, 0x00, 0x01, 0x00, 0x00);

						// I do not know how to execute this for others, so it is for Sora only at this moment.

						if (_currentStack[0] == 0x01)
						{
							YS::SHEET::Save(YS::SHEET::SheetBuff + 0xC308);
							YS::SHEET::Load(YS::SHEET::SheetBuff + 0xC308, nullptr);
						}

						// The queued request has successfully been processed. Clear it.
						memset(_partPtr, 0x00, 0x10);
					}
				}
			}			

			public:
			static inline auto Init = FindSymbol<char* (*)(char* addr, char* objentry, char* partyObject, int part, int hand, int priority)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x1FC);

			static inline auto HotswapWeapon = &_hotswapWeapon;
		};
	}
}