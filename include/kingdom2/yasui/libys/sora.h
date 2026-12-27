 #pragma once

#include <module_mgr.h>

#include <kingdom2/yasui/libys/changein.h>
#include <kingdom2/yasui/libys/motion.h>
#include <kingdom2/yasui/libys/effect.h>
#include <kingdom2/yasui/libys/limit.h>
#include <kingdom2/yasui/libys/summon.h>
#include <kingdom2/yasui/libys/player.h>
#include <kingdom2/yasui/libys/battlereport.h>
#include <kingdom2/yasui/libys/changeform.h>
#include <kingdom2/yasui/libys/party.h>

extern "C"
{
	namespace YS
	{
		class __declspec(dllexport) SORA
		{
			public:
			struct COMMAND_INFO
			{
				HMODULE Module;
				short ID;
				void (*Execute)(char*);
			};

			static inline deque<COMMAND_INFO> REGISTERED_COMMANDS;

			static inline auto GetEntryID = FindSymbol<short(*)(int form)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0xFD);
			static inline auto Sora = FindSymbol<char**>("\x48\x89\x5C\x24\x08\x57\x48\x83\xEC\x30\xF3\x0F\x10\x44\x24\x68\x41\x8B\xD8\x48\x8B\x44\x24\x60\x48\x8B\xF9\xF3\x0F\x11\x44\x24\x28\x48\x89\x44\x24\x20\xE8\x00\x00\x00\x00\x33\xc0\x48\x8D\x0D\x00\x00\x00\x00\x48\x89\x87\x08\x0E\x00\x00\x48\x89\x87\x10\x0E\x00\x00\xE8\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxxxx????xxxxxxxxxxxxxxx????", 0x53);
			static inline auto IsChanging = FindSymbol<bool(*)(char* playerObject)>("\x44\x89\x4C\x24\x20\x48\x89\x4C\x24\x08\x53\x56\x57\x41\x54\x41\x55\x41\x57\x48\x83\xEC\x38", "xxxxxxxxxxxxxxxxxxxxxxx", 0x192);

			static void _OVR_exec_command_player(char* player, char* elem)
			{
				auto _fetchId = *reinterpret_cast<short*>(elem);

				auto _fetchExec = *reinterpret_cast<short*>(elem + 0x02);
				auto _fetchArg = *reinterpret_cast<short*>(elem + 0x04);

				auto _fetchScore = *reinterpret_cast<short*>(elem + 0x2A);
				auto _fetchGroup = elem[0x2E];

				auto _fetchArgPtr0 = *reinterpret_cast<char**>(player + 0x5C0);
				auto _fetchArgPtr1 = *reinterpret_cast<char**>(player + 0xDD0);

				auto _fetchPredicate = [_fetchExec](COMMAND_INFO x) { return x.ID == _fetchExec; };
				auto _fetchIterator = find_if(REGISTERED_COMMANDS.begin(), REGISTERED_COMMANDS.end(), _fetchPredicate);

				if (_fetchIterator != REGISTERED_COMMANDS.end())
				{
					_fetchIterator->Execute(elem);
					return;
				}

				switch (_fetchExec)
				{
					case 0x02C3:
					case 0x0051:
						YS::LIMIT::Start(*reinterpret_cast<short*>(_fetchArgPtr1 + 0x0A), player);
						return;
					case 0x013C:
						YS::SUMMON::End();
						_fetchArgPtr0[0x1AF] = 0x01;
						return;
					case 0x0049:
					{
						auto _fetchParamIntPtr = *reinterpret_cast<int*>(_fetchArgPtr1 + 0x10);
						YS::MOTION::start(player + 0x158, 0x89, 0.00, 0.00);
						YS::MOTION::push(player + 0x158, 0x00, 0.00, 0.00, nullptr);
						YS::PARTY::voice_part(player, YS::MEMBER::get_part(YS::MEMBER::Get(UINT32_MAX), 0x03));
						YS::CHANGEIN::Start(PC::CONVERTER::INTPTR_TO_POINTER(_fetchParamIntPtr));
					}	return;
					case 0x0048:
						YS::MOTION::start(player + 0x158, 0x8A, 0.00, 0.00);
						*reinterpret_cast<char**>(player + 0xE08) = ryj::PAX::start(YS::EFFECT::SystemPax, 0x0013, 0x00, 0x01, 0x00, player);
						YS::SHEET::sub_drive_count(_fetchArgPtr0, elem[0x1C]);
						YS::SUMMON::Start(player, _fetchId);
						return;
					case 0x0005:
						YS::CHANGEFORM::Start(player, 0x00);
						*reinterpret_cast<int*>(player + 0x120) |= 0x100;
						return;
					case 0x04:
						auto _fetchAnti = YS::ANTI_FORM::CheckForm(player, elem[0x04]);
						auto _fetchForm = YS::COMMAND_ELEM::GetForm(_fetchAnti);
						YS::SHEET::sub_drive_count(_fetchArgPtr0, _fetchForm[0x1C]);
						YS::BATTLE_REPORT::IncrementFormCount(_fetchAnti);
						YS::CHANGEFORM::Start(player, _fetchAnti);
						return;
				}

				YS::PLAYER::_OVR_exec_command_player(player, elem);
				return;
			}

			private:
			static bool _init()
			{
				ReplaceFunction("\x48\x89\x5C\x24\x10\x56\x48\x83\xEC\x30\x44\x0F\xB7\x42\x02\x48", "xxxxxxxxxxxxxxxx", _OVR_exec_command_player, true);
				return true;
			}

			static inline bool _doInit = _init();
		};
	}
}