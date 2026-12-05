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

static unsigned char* FetchDisplacement(unsigned char* instruction)
{
    auto _isCall = instruction[0x00] == 0xE8 || instruction[0x00] == 0xE9;

    if (_isCall)
        return *reinterpret_cast<int*>(instruction + 0x01) + instruction + 0x05;

    auto _isOverride = instruction[0x00] == 0x66;
    auto _isPrefixed = (instruction[_isOverride] & 0xF0) == 0x40 && instruction[_isOverride] & 0x0C;

    auto _isWideOpcode = instruction[_isOverride + _isPrefixed] == 0x0F;

    auto _isLoadAddress = instruction[_isOverride + _isPrefixed] == 0x8D;

    auto _isMoveRegister = instruction[_isOverride + _isPrefixed] == 0x8B || instruction[_isOverride + _isPrefixed] == 0x89 || instruction[_isOverride + _isPrefixed] == 0x88;
    auto _isMoveImmediate = instruction[_isOverride + _isPrefixed] == 0xC6 || instruction[_isOverride + _isPrefixed] == 0xC7;

    auto _isCompareRegister = instruction[_isOverride + _isPrefixed] == 0x38 || instruction[_isOverride + _isPrefixed] == 0x39;
    auto _isCompareImmediate = instruction[_isOverride + _isPrefixed] == 0x80 || instruction[_isOverride + _isPrefixed] == 0x83;

    auto _isMoveExtend = _isWideOpcode && (instruction[_isOverride + _isPrefixed + _isWideOpcode] == 0xB6 || instruction[_isOverride + _isPrefixed + _isWideOpcode] == 0xB7);
    auto _isCompareFloating = _isWideOpcode && instruction[_isOverride + _isPrefixed + _isWideOpcode] == 0x2F;

    auto _fetchDispOffset = instruction + _isOverride + _isPrefixed + _isWideOpcode + 0x02;

    if (_isLoadAddress || _isMoveRegister || _isCompareRegister || _isCompareFloating || _isMoveExtend)
    {
        auto _fetchEnsure = instruction[_isOverride + _isPrefixed + _isWideOpcode + 0x01];

        if ((_fetchEnsure & 0x05 || _fetchEnsure & 0x0D) && _fetchEnsure <= 0x3D)
            return *reinterpret_cast<int*>(_fetchDispOffset) + _fetchDispOffset + 0x04;
    }

    else if (_isMoveImmediate && instruction[_isOverride + _isPrefixed + _isWideOpcode + 0x01] == 0x05)
    {
        auto _variableSize = instruction[_isOverride + _isPrefixed + _isWideOpcode] == 0xC6 || instruction[_isOverride + _isPrefixed + _isWideOpcode] == 0x80 ? 0x01 : (_isOverride ? 0x02 : 0x04);
        return *reinterpret_cast<int*>(_fetchDispOffset) + _fetchDispOffset + 0x04 + (_variableSize);
    }

    else if (_isCompareImmediate)
    {
        auto _fetchEnsure = instruction[_isOverride + _isPrefixed + _isWideOpcode + 0x01];

        if ((_fetchEnsure & 0x05 || _fetchEnsure & 0x0D) && _fetchEnsure <= 0x3D)
            return *reinterpret_cast<int*>(_fetchDispOffset) + _fetchDispOffset + 0x04 + 0x01;
    }

    else
        return nullptr;
}

template <typename T>
static T FindSymbol(const char* pattern, const char* mask, int offset = 0x00)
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
            return reinterpret_cast<T>(offset > 0x00 ? FetchDisplacement(_currPtr + offset) : _currPtr);
    }

    return T{};
}

static void ReplaceFunction(const char* pattern, const char* mask, void* function)
{
    auto _fetchTarget = FindSymbol<unsigned char*>(pattern, mask);

    auto _fetchSource = reinterpret_cast<unsigned char*>(function);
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
    *(_fetchTarget + 0x0E) = 0xC3;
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
