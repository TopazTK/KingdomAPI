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

using namespace std;

static char* moduleStart;
static char* moduleEnd;

static bool ReplaceFunction(const char* pattern, const char* mask, void* function)
{
    vector<uint8_t> _absoluteInstructionJMP =
    {
        0xFF, 0x25, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    DWORD64 _fetchImageBase;

    auto _fetchFunction = FindSymbol<DWORD64>(pattern, mask);
    auto* _fetchLookup = RtlLookupFunctionEntry(_fetchFunction, &_fetchImageBase, nullptr);

    if (!_fetchLookup || _fetchImageBase + _fetchLookup->BeginAddress != _fetchFunction)
        return false;

    fill(_fetchFunction, _fetchImageBase + _fetchLookup->EndAddress, 0x90);

    *reinterpret_cast<short*>(_fetchFunction) = 0x25FF;
    *reinterpret_cast<int*>(_fetchFunction + 0x02) = 0x00;

    *reinterpret_cast<void**>(_fetchFunction + 0x06) = function;
}

template <typename T>
static T FindSymbol(const char* pattern, const char* mask)
{
    auto _patternLen = strlen(mask);
    auto _maxSearch = moduleEnd - _patternLen;

    for (unsigned char* _currPtr = moduleStart; _currPtr < _maxSearch; ++_currPtr)
    {
        size_t _procBytes = 0;

        for (; _procBytes < _patternLen; ++_procBytes)
        {
            if (mask[_procBytes] != '?' && pattern[_procBytes] != _currPtr[_procBytes])
                break;
        }

        if (_procBytes == _patternLen)
            return reinterpret_cast<T>(_currPtr);
    }

    return T{};
}

template <typename T>
static T FetchFunctionFromCall(const char* pattern, const char* mask, size_t callOffset = 0)
{
    auto _fetchSignature = FindSymbol<char*>(pattern, mask);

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
    auto _fetchSignature = FindSymbol<char*>(pattern, mask);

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
    char* _fetchSignature = FindSymbol<char*>(pattern, mask);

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
