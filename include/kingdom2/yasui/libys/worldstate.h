#pragma once

#include <module_mgr.h>

extern "C"
{
	namespace YS
	{
		struct __declspec(dllexport) WORLDSTATE
		{
		public:
			char State;
			char Scenario;
			char ScenarioState;
			char Flag;
		};
	}
}