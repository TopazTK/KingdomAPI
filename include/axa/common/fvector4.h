#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace Axa
    {
        class __declspec(dllexport) FVECTOR4
        {
        public:
            static inline auto minusEq = FindSymbol<void(*)(float* vector1, float* vector2)>("\xF3\x0F\x10\x01\x48\x8B\xC1\xF3\x0F\x5C\x02\xF3\x0F\x11\x01\xF3", "xxxxxxxxxxxxxxxx");
            static inline auto plusEq = FindSymbol<void(*)(float* vector1, float* vector2)>("\xF3\x0F\x10\x02\x48\x8B\xC1\xF3\x0F\x58\x01\xF3\x0F\x11\x01\xF3", "xxxxxxxxxxxxxxxx");
        };
    }
}