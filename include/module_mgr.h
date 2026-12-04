#pragma once

#include <map>
#include <string>
#include <vector>
#include <locale>
#include <fstream>
#include <codecvt>
#include <iostream>
#include <filesystem>
#include <string_view> 

#include <Windows.h>
#include <Psapi.h>

using namespace std;

static unsigned char* moduleStart;
static unsigned char* moduleEnd;

template <typename T>
static T FindSymbol(const char* pattern, const char* mask)
{
    if (!moduleStart)
    {
        auto _fetchModule = GetModuleHandle(NULL);
        moduleStart = reinterpret_cast<unsigned char*>(_fetchModule);

        MODULEINFO _fetchInfo = {};
        GetModuleInformation(GetCurrentProcess(), _fetchModule, &_fetchInfo, sizeof(_fetchInfo));

        moduleEnd = moduleStart + _fetchInfo.SizeOfImage;
    }

    auto _patternLen = strlen(mask);
    auto _maxSearch = moduleEnd - _patternLen;

    auto _patternUnsigned = reinterpret_cast<const unsigned char*>(pattern);
    auto _maskUnsigned = reinterpret_cast<const unsigned char*>(mask);

    for (auto _currPtr = moduleStart; _currPtr < _maxSearch; _currPtr++)
    {
        size_t _procBytes = 0;

        for (; _procBytes < _patternLen; _procBytes++)
        {
            if (_maskUnsigned[_procBytes] != '?' && _patternUnsigned[_procBytes] != _currPtr[_procBytes])
                break;
        }

        if (_procBytes == _patternLen)
            return reinterpret_cast<T>(_currPtr);
    }

    return T{};
}

static void ReplaceFunction(const char* pattern, const char* mask, void* function)
{
    auto _fetchTarget = FindSymbol<unsigned char*>(pattern, mask);

    auto _fetchSource = reinterpret_cast<char*>(function);
    auto _fetchOffset = *reinterpret_cast<int*>(_fetchSource + 0x01);

    for (auto _currPtr = _fetchTarget; _currPtr < moduleEnd; _currPtr++)
    {
        if (*_currPtr == 0xC3)
        {
            auto _isProper = true;
            auto _fetchAligned = _currPtr + (reinterpret_cast<long long>(_currPtr) & 0x0F);

            for (auto _fetchPtr = _currPtr + 0x01; _fetchPtr < _fetchAligned; _fetchPtr++)
            {
                if (*_fetchPtr != 0xCC)
                {
                    _isProper = false;
                    break;
                }
            }

            if (_isProper)
                memset(_fetchTarget, 0x90, _fetchAligned - _fetchTarget);

            break;
        }
    }

    *reinterpret_cast<short*>(_fetchTarget) = 0x25FF;
    *reinterpret_cast<int*>(_fetchTarget + 0x02) = 0x00;

    *reinterpret_cast<void**>(_fetchTarget + 0x06) = _fetchSource + _fetchOffset + 0x05;
    *reinterpret_cast<int*>(_fetchTarget + 0x0E) = 0x909090C3;
}

template <typename T>
static T FetchFunctionFromCall(const char* pattern, const char* mask, size_t callOffset = 0)
{
    auto _fetchSignature = FindSymbol<unsigned char*>(pattern, mask);

    if (!_fetchSignature)
        return nullptr;

    _fetchSignature += callOffset;

    if (_fetchSignature[0x00] != 0xE8 && _fetchSignature[0x00] != 0xE9)
        return T{};

    auto relOffset = *reinterpret_cast<int*>(_fetchSignature + 0x01);
    return reinterpret_cast<T>(_fetchSignature + 0x05 + relOffset);
}

template <typename T>
static T FetchRelativePointer(const char* pattern, const char* mask, size_t relOffset = 0)
{
    auto _fetchSignature = FindSymbol<unsigned char*>(pattern, mask);

    if (!_fetchSignature)
        return T{};

    auto _fetchValue = *reinterpret_cast<int*>(_fetchSignature + relOffset);
    return reinterpret_cast<T>(_fetchSignature + _fetchValue + relOffset + 0x04);
}

template <typename T>
static T FetchRelativePointer(char* addr, size_t relOffset = 0)
{
    auto _fetchValue = *reinterpret_cast<int*>(addr + relOffset);
    return reinterpret_cast<T>(addr + _fetchValue + relOffset + 0x04);
}

template <typename T>
static T FetchAbsolutePointer(const char* pattern, const char* mask, size_t relOffset = 0)
{
    char* _fetchSignature = FindSymbol<unsigned char*>(pattern, mask);

    if (!_fetchSignature)
        return T{};

    auto _fetchValue = *reinterpret_cast<int*>(_fetchSignature + relOffset);
    return reinterpret_cast<T>(moduleStart + _fetchValue);
}

extern "C"
{
    class __declspec(dllexport) MemoryMgr
    {
        static void* LinkSymbol(const char* rawName)
        {
            #pragma comment(linker, "/EXPORT:_linkSymbol=" __FUNCDNAME__)

            auto _fetchNameRAW = string_view(rawName);
            auto _fetchObject = _fetchNameRAW.find("1?");

            if (_fetchObject == string_view::npos)
                return nullptr;

            auto _fetchBegin = _fetchObject + 1;
            auto _fetchEnd = _fetchNameRAW.rfind("@@YA");

            if (_fetchEnd == string_view::npos || _fetchEnd < _fetchBegin)
                return nullptr;

            auto _fetchName = string(_fetchNameRAW.substr(_fetchBegin, _fetchEnd - _fetchBegin));
            auto _fetchModule = GetModuleHandle(L"KingdomAPI.dll");

            return *reinterpret_cast<void**>(GetProcAddress(_fetchModule, _fetchName.c_str()));
        }
    };
}
