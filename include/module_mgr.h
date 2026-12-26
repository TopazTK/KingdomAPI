#pragma once

#include <set>
#include <map>
#include <deque>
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
#include <bitset>
#include <intrin.h>

using namespace std;

static unsigned char* moduleStart;
static unsigned char* moduleEnd;

static unsigned char* FetchDisplacement(unsigned char* instruction)
{
    auto _isPrefixed = instruction[0x00] == 0xF3 || (instruction[0x00] >= 0x64 && instruction[0x00] <= 0x67);
    auto _isContainREX = (instruction[_isPrefixed] & 0xF0) == 0x40;
    auto _isOpcodeWide = instruction[_isPrefixed + _isContainREX] == 0x0F;
    auto _fetchOpcode = instruction[_isPrefixed + _isContainREX + _isOpcodeWide];

    auto _fetchValueREX = bitset<4>(instruction[_isPrefixed] & 0x0F);
    auto _fetchModResult = false;

    if (_isOpcodeWide)
        _fetchModResult = (_fetchOpcode & 0xF0) != 0x80;

    else
        _fetchModResult = _fetchModResult = (_fetchOpcode & 0xF0) != 0x70 && (_fetchOpcode & 0xBC) != 0xA0 && (_fetchOpcode & 0xFE) != 0xE8 && _fetchOpcode != 0xEB;

    if (_fetchModResult)
    {
        auto _fetchModRM = bitset<8>(instruction[_isPrefixed + _isContainREX + _isOpcodeWide + 0x01]);

        auto _isRelativeRIP = !_fetchModRM[0x07] && !_fetchModRM[0x06] && _fetchModRM[0x02] && !_fetchModRM[0x01] && _fetchModRM[0x00];
        auto _isContainSIB = !(_fetchModRM[0x07] && _fetchModRM[0x06]) && _fetchModRM[0x02] && !_fetchModRM[0x01] && !_fetchModRM[0x00];

        auto _isDisp08 = !_fetchModRM[0x07] && _fetchModRM[0x06];
        auto _isDisp32 = _fetchModRM[0x07] && !_fetchModRM[0x06];

        auto _fetchOffset = _isPrefixed + _isContainREX + _isOpcodeWide + 0x02 + _isContainSIB;

        if (!_isRelativeRIP && !_isDisp08 && !_isDisp32)
            return nullptr;

        auto _isImm08 = _fetchOpcode == 0x6B || _fetchOpcode == 0x80 || _fetchOpcode == 0x83 || _fetchOpcode == 0xC0 || _fetchOpcode == 0xC1 || _fetchOpcode == 0xC6 || _fetchOpcode == 0xF6;
        auto _isImm16 = _isPrefixed && (_fetchOpcode == 0x69 || _fetchOpcode == 0x81 || _fetchOpcode == 0xC7 || _fetchOpcode == 0xF7);
        auto _isImm32 = !_isPrefixed && (_fetchOpcode == 0x69 || _fetchOpcode == 0x81 || _fetchOpcode == 0xC7 || _fetchOpcode == 0xF7);

        auto _fetchDisp = _isDisp08 ? *reinterpret_cast<char*>(instruction + _fetchOffset) : *reinterpret_cast<int*>(instruction + _fetchOffset);
        auto _fetchReturn = _isRelativeRIP ? instruction + _fetchOffset + _fetchDisp + (_isDisp08 ? 0x01 : 0x04) : moduleStart + _fetchDisp;

        return _fetchReturn + _isImm08 + (_isImm16 * 0x02) + (_isImm32 * 0x04);
    }

    else
    {
        auto _fetchOffset = _isPrefixed + _isContainREX + _isOpcodeWide + 0x01;
        auto _isRel08 = (_fetchOpcode & 0xF0) == 0x70 || _fetchOpcode == 0xE3 || _fetchOpcode == 0xEB;
        auto _isRel32 = (_fetchOpcode & 0xFE) == 0xE8 || (_isOpcodeWide && (_fetchOpcode & 0xF0) == 0x80) || (!_isPrefixed && _fetchOpcode >= 0xA0 && _fetchOpcode <= 0xA3);
        auto _isRel64 = _isPrefixed && _fetchOpcode >= 0xA0 && _fetchOpcode <= 0xA3;

        if (_isRel08)
            return instruction + _fetchOffset + *reinterpret_cast<char*>(instruction + _fetchOffset) + 0x01; 

        else if (_isRel32)
            return instruction + _fetchOffset + *reinterpret_cast<int*>(instruction + _fetchOffset) + 0x04;

        else if (_isRel64)
            return instruction + _fetchOffset + *reinterpret_cast<long long*>(instruction + _fetchOffset) + 0x08;

        else
            return nullptr;
    }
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

static void ReplaceFunction(const char* pattern, const char* mask, void* function, bool ignoreSize = false)
{
    auto _fetchTarget = FindSymbol<unsigned char*>(pattern, mask);

    auto _fetchSource = reinterpret_cast<unsigned char*>(function);
    auto _fetchOffset = *_fetchSource == 0xE9 ? FetchDisplacement(_fetchSource) : nullptr;

    if (!ignoreSize)
    {
        for (auto _currPtr = _fetchTarget; _currPtr < moduleEnd; _currPtr++)
        {
            if (*_currPtr == 0xC3)
            {
                auto _isProper = true;

                auto _fetchInteger = reinterpret_cast<long long>(_currPtr);

                auto _discardNibble = _fetchInteger & ~0x0F;
                auto _fetchNibble = _fetchInteger & 0x0F;
                auto _fetchDifference = 0x10 - _fetchNibble;

                auto _fetchAligned = reinterpret_cast<unsigned char*>(_discardNibble + _fetchDifference + _fetchNibble);

                for (auto _fetchPtr = _currPtr + 0x01; _fetchPtr < _fetchAligned; _fetchPtr++)
                {
                    if (*_fetchPtr != 0xCC)
                    {
                        _isProper = false;
                        break;
                    }
                }

                if (_isProper)
                {
                    memset(_fetchTarget, 0x90, _fetchAligned - _fetchTarget);
                    break;
                }
            }
        }
    }

    else
        memset(_fetchTarget, 0x90, 0x10);

    *reinterpret_cast<short*>(_fetchTarget) = 0x25FF;
    *reinterpret_cast<int*>(_fetchTarget + 0x02) = 0x00;

    *reinterpret_cast<void**>(_fetchTarget + 0x06) = _fetchOffset == nullptr ? _fetchSource : _fetchOffset;
    *(_fetchTarget + 0x0E) = 0xC3;
}

extern "C"
{
    static map<string, map<string, unsigned char*>> REROUTE_LIST;

    class __declspec(dllexport) MemoryMgr
    {
        static void* LinkSymbol(const char* rawName)
        {
            #pragma comment(linker, "/EXPORT:_linkSymbol=" __FUNCDNAME__)

            auto _fetchReturn = reinterpret_cast<char*>(_ReturnAddress());

            string _fetchCallerName;
            HMODULE _fetchCaller = nullptr;

            if (GetModuleHandleExA(0x06, _fetchReturn, &_fetchCaller))
            {
                char _fetchPath[MAX_PATH];

                GetModuleFileNameA(_fetchCaller, _fetchPath, MAX_PATH);
                filesystem::path _fetchPathFS(_fetchPath);

                _fetchCallerName = _fetchPathFS.filename().string();
            }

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
        };

        static void* RerouteFunction(const char* rawName, void* function)
        {
            #pragma comment(linker, "/EXPORT:_rerouteFunction=" __FUNCDNAME__)

            auto _fetchReturn = reinterpret_cast<char*>(_ReturnAddress());

            string _fetchCallerName;
            HMODULE _fetchCaller = nullptr;

            if (GetModuleHandleExA(0x06, _fetchReturn, &_fetchCaller))
            {
                char _fetchPath[MAX_PATH];

                GetModuleFileNameA(_fetchCaller, _fetchPath, MAX_PATH);
                filesystem::path _fetchPathFS(_fetchPath);

                _fetchCallerName = _fetchPathFS.filename().string();
            }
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

            auto _fetchTarget = *reinterpret_cast<unsigned char**>(GetProcAddress(_fetchModule, _fetchName.c_str()));
            auto _fetchSource = reinterpret_cast<unsigned char*>(function);

            if (REROUTE_LIST.contains(_fetchCallerName))
                REROUTE_LIST[_fetchCallerName].emplace(_fetchName, _fetchSource);

            else
            {
                auto _fetchVector = map<string, unsigned char*>();
                _fetchVector.emplace(_fetchName, _fetchSource);
                REROUTE_LIST.emplace(_fetchCallerName, _fetchVector);
            }

            return _fetchTarget;
        }
    };
}
