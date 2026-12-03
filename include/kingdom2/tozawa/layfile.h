#pragma once

#include <module_mgr.h>

extern "C"
{
    namespace Tz
    {
        class __declspec(dllexport) LayFile
        {
            public:
            static inline auto buildData = FindSymbol<void(*)(char* layout, char* data)>("\x40\x53\x48\x83\xEC\x20\x48\x8B\xC2\x48\x89\x51\x08\x48\x8B\xD9\xBA\x1C\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxx");

            /*
                static char* getFileAddress(char* layfile)
                {
                    return *reinterpret_cast<char**>(layfile + 0x08);
                }

                static char* getLadAddress(char* layfile, int n)
                {
                    auto _fetchBinarc = *reinterpret_cast<char**>(layfile + 0x08);
                    auto _fetchCount = *reinterpret_cast<int*>(layfile + 0x18);

                    if (n >= _fetchCount)
                        return nullptr;

                    auto _fetchInfo = YS::BINARC::get_info(_fetchBinarc, 0x1C, n);
                    auto _fetchIntPtr = *reinterpret_cast<int*>(_fetchInfo + 0x08);

                    return PC::CONVERTER::INTPTR_TO_POINTER(_fetchIntPtr);
                }

                static char* getImzAddress(char* layfile, int n)
                {
                    auto _fetchBinarc = *reinterpret_cast<char**>(layfile + 0x08);
                    auto _fetchCount = *reinterpret_cast<int*>(layfile + 0x18);

                    if (n >= _fetchCount)
                        return nullptr;

                    auto _fetchInfo = YS::BINARC::get_info(_fetchBinarc, 0x1D, n);
                    auto _fetchIntPtr = *reinterpret_cast<int*>(_fetchInfo + 0x08);

                    return PC::CONVERTER::INTPTR_TO_POINTER(_fetchIntPtr);
                };
            */
        };
    };
}