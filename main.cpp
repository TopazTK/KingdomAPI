#include "module_mgr.h"
#include "main.h"

using namespace std;

bool IS_INIT;
bool IS_STEAM;

int KAPI_GAME = 0x02;
int KAPI_VERSION = 0x03;

string MOD_PATH;

struct BINARY_INFO
{
    string Name;
    bool IsValid;
    int Priority;
    HMODULE Module;
    void(*Execute)(char*);
    bool(*Initialize)(const char*);
};

struct REROUTE_INFO
{
    HMODULE Module;
    string MangledName;
    void* (*Source)(void*, void*, void*, void*);
    void* (*Destination)(void*, void*, void*, void*);
    vector<unsigned char> OriginalData;
};

set<string> PROCESS_LABELS;
deque<REROUTE_INFO> PROCESS_FUNCTIONS;

multimap<int, BINARY_INFO, greater<int>> PROCESS_BINARY;

HMODULE MAIN_MODULE = GetModuleHandle(L"KingdomAPI.dll");

static void task_exec(char* task)
{
    while (true)
    {
        for (auto _fetchInfoPtr = PROCESS_BINARY.begin(); _fetchInfoPtr != PROCESS_BINARY.end(); )
        {
            try
            {
                if (_fetchInfoPtr->second.Execute)
                    _fetchInfoPtr->second.Execute(task);

                _fetchInfoPtr++;
            }

            catch (...)
            {
                if (_fetchInfoPtr->second.Module)
                {
                    auto _fetchModule = _fetchInfoPtr->second.Module;
                    auto _fetchPredicate = [_fetchModule](auto& _fetchEntry) { return _fetchEntry.Module == _fetchModule; };

                    for (auto _fetchEntry : PROCESS_FUNCTIONS)
                    {
                        if (_fetchEntry.Module == _fetchInfoPtr->second.Module)
                            memcpy(_fetchEntry.Source, _fetchEntry.OriginalData.data(), _fetchEntry.OriginalData.size());
                    }

                    erase_if(PROCESS_FUNCTIONS, _fetchPredicate);
                    erase_if(YS::SORA::REGISTER_COMMAND, _fetchPredicate);

                    FreeLibrary(_fetchModule);
                }

                _fetchInfoPtr = PROCESS_BINARY.erase(_fetchInfoPtr);
            }
        }

        TASK::sleep(task, 0x00);
    }
}

static void* handle_reroute(void* _arg1, void* _arg2, void* _arg3, void* _arg4, REROUTE_INFO* rerouteInfo)
{
    try
    {
        return rerouteInfo->Destination(_arg1, _arg2, _arg3, _arg4);
    }

    catch (...)
    {
        auto _fetchModule = rerouteInfo->Module;
        auto _fetchPredicate = [_fetchModule](auto& _fetchEntry) { return _fetchEntry.Module == _fetchModule; };

        for (auto _fetchEntry : PROCESS_FUNCTIONS)
        {
            if (_fetchEntry.Module == rerouteInfo->Module)
                memcpy(_fetchEntry.Source, _fetchEntry.OriginalData.data(), _fetchEntry.OriginalData.size());
        }

        erase_if(PROCESS_FUNCTIONS, _fetchPredicate);
        erase_if(YS::SORA::REGISTER_COMMAND, _fetchPredicate);

        FreeLibrary(_fetchModule);

        return rerouteInfo->Source(_arg1, _arg2, _arg3, _arg4);
    }
}

extern "C"
{
    __declspec(dllexport) void OnInit(wchar_t* mod_path)
    {
        auto _fetchWStrPath = wstring(mod_path);
        MOD_PATH = string(_fetchWStrPath.begin(), _fetchWStrPath.end());

        IS_STEAM = GetModuleHandle(L"steam_api64.dll");

        auto _saveCheckFunction = IS_STEAM ? FindSymbol<char*>("\x40\x55\x56\x57\x48\x81\xEC\xA0\x00\x00\x00\x48\xC7\x44\x24\x38\xFE\xFF\xFF\xFF\x48\x89\x9C\x24\xD0\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x84\x24\x90\x00\x00\x00\x8B\xF1\x89\x0D\x00\x00\x00\x00\x89\x15\x00\x00\x00\x00\x33\xED\x8D\x5D\x01\x48\x39\x2D\x00\x00\x00\x00\x0F\x85\x00\x00\x00\x00\xB9\x78\x01\x00\x00\xE8\x00\x00\x00\x00\x48\x89\x44\x24\x30\x48\x85\xC0\x74\x1D", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxxxxxxxxxxxxxx????xx????xxxxxxxx????xx????xxxxxx????xxxxxxxxxx")
                                           : FindSymbol<char*>("\x40\x57\x48\x83\xEC\x50\x48\xC7\x44\x24\x30\xFE\xFF\xFF\xFF\x48\x89\x5C\x24\x70\x48\x89\x74\x24\x78\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x44\x24\x48\x8B\xF9\x89\x0D\x00\x00\x00\x00\x89\x15\x00\x00\x00\x00\x33\xF6\x48\x39\x35\x00\x00\x00\x00\x0F\x85\x3D\x01\x00\x00\xB9\x78\x01\x00\x00\xE8\x00\x00\x00\x00\x48\x89\x44\x24\x38\x48\x85\xC0\x74\x1D\x45\x33\xC9\x44\x8B\x05", "xxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxxxxxxxxxxx????xx????xxxxx????xxxxxxxxxxxx????xxxxxxxxxxxxxxxx");

        memset(_saveCheckFunction + (IS_STEAM ? 0x189 : 0x138), 0x90, 0x05);
        memset(_saveCheckFunction + (IS_STEAM ? 0x196 : 0x145), 0x90, 0x02);

        memcpy(_saveCheckFunction + (IS_STEAM ? 0x1A1 : 0x150), "\xEB", 0x01);

        if (IS_STEAM)
        {
            auto _campSwitcherFunction = FindSymbol<char*>("\x40\x53\x55\x56\x57\x41\x57\x48\x83\xEC\x40\xE8\x00\x00\x00\x00\x48\x8B\x3D", "xxxxxxxxxxxx????xxx");
            auto _campCopierFunction = FindSymbol<char*>("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x40\x4C\x8D\x05", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxx");

            memset(_campSwitcherFunction + 0xAF, 0xEB, 0x01);
            memset(_campCopierFunction + 0x1A, 0x90, 0x4E);

            auto _titleCopierFunction = FindSymbol<char*>("\x48\x89\x5C\x24\x10\x57\x48\x81\xEC\xB0\x00\x00\x00\x48\x8B\x05", "xxxxxxxxxxxxxxxx");
            auto _titleSwitcherFunction = FindSymbol<char*>("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x20\xE8\x00\x00\x00\x00\x48\x8B\x3D", "xxxxxxxxxxxxxxxx????xxx");

            memset(_titleSwitcherFunction + 0xAE, 0xEB, 0x01);
            memset(_titleCopierFunction + 0x2C, 0x90, 0x4E);
        }

        auto _hotpatchNullTask = FindSymbol<char*>("\x49\x8B\x40\x18\xC7\x40\x04\x40\x3F\x3F\x3F\x49\x8B\x48\x18\x48\x8D\x41\x08\x49\x89\x40\x18\x8B\x02\x89\x01\xC3", "xxxxxxxxxxxxxxxxxxxxxxxxxxxx");

        memcpy(_hotpatchNullTask + 0x17, "\xEB\x22\x89\x01\xC3", 0x05);
        memcpy(_hotpatchNullTask + 0x3B, "\x83\xFA\x04\x74\xDB\x8B\x02\xEB\xD5", 0x09);

        auto _voiceLinePatch = FindSymbol<char*>("\x40\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x8D\x6C\x24\xE0\x48\x81\xEC\x20\x01\x00\x00\x48\xC7\x44\x24\x60\xFE\xFF\xFF\xFF\x48\x89\x9C\x24\x60\x01\x00\x00\x48\x8B\x05\x00\x00\x00\x00", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????");
        memcpy(_voiceLinePatch + 0x162, "\x31\xC0\x90\x90\x90", 0x05);

        auto _fetchVolumeFloats = FindSymbol<float*>("\xCD\xCC\xCC\x3D\xCD\xCC\x4C\x3E", "xxxxxxxx");
        *_fetchVolumeFloats = 0.00F;
    }

    __declspec(dllexport) void OnFrame()
    {
        if (!IS_INIT)
        {
            auto _fetchFake = YS::MESSAGE::GetData(0x0ADC);

            if (!_fetchFake)
                return;

            auto _fetchFiles = filesystem::directory_iterator(MOD_PATH + "\\dll\\binaries\\");

            for (auto _fetchFile : _fetchFiles)
            {
                if (_fetchFile.is_regular_file())
                {
                    auto _fetchPath = _fetchFile.path().string();
                    auto _fetchFileName = _fetchFile.path().filename().string();

                    if (_fetchFileName.rfind("dll") == -1)
                        continue;

                    auto _moduleHandle = LoadLibraryA(_fetchPath.c_str());

                    if (_moduleHandle)
                    {
                        auto _fetchGameAPI = reinterpret_cast<int*>(GetProcAddress(_moduleHandle, "KAPI_TargetGame"));
                        auto _fetchVersionAPI = reinterpret_cast<int*>(GetProcAddress(_moduleHandle, "KAPI_MinimumVersion"));

                        if ((!_fetchGameAPI && !_fetchVersionAPI) || *_fetchGameAPI != KAPI_GAME || *_fetchVersionAPI > KAPI_VERSION)
                        {
                            REROUTE_LIST.erase(_fetchFileName);
                            FreeLibrary(_moduleHandle);
                            continue;
                        }

                        auto _fetchPriorityAPI = reinterpret_cast<int*>(GetProcAddress(_moduleHandle, "KAPI_Priority"));

                        auto _fetchExecute = reinterpret_cast<void(*)(char*)>(GetProcAddress(_moduleHandle, "KAPI_Execute"));
                        auto _fetchInitialize = reinterpret_cast<bool(*)(const char*)>(GetProcAddress(_moduleHandle, "KAPI_Initialize"));

                        auto _fetchBinary = BINARY_INFO
                        {
                            _fetchFileName,
                            true,
                            _fetchPriorityAPI ? *_fetchPriorityAPI : 0x01,
                            _moduleHandle,
                            _fetchExecute,
                            _fetchInitialize
                        };

                        PROCESS_BINARY.insert(PROCESS_BINARY.end(), { _fetchBinary.Priority, _fetchBinary });
                    }
                }
            }

            for (auto _fetchInfo : PROCESS_BINARY)
            {
                auto _fetchBinary = _fetchInfo.second;
                auto _tryInit = _fetchBinary.Initialize(MOD_PATH.c_str());

                if (!_tryInit)
                {
                    FREE_BINARY:
                    auto _fetchPredicate = [_fetchBinary](auto& _fetchEntry) { return _fetchEntry.Module == _fetchBinary.Module; };

                    erase_if(PROCESS_FUNCTIONS, _fetchPredicate);
                    erase_if(YS::SORA::REGISTER_COMMAND, _fetchPredicate);

                    REROUTE_LIST.erase(_fetchBinary.Name);

                    FreeLibrary(_fetchBinary.Module);
                    _fetchBinary.IsValid = false;

                    continue;
                }

                else
                {
                    auto _fetchFake = YS::MESSAGE::GetData(0x0ADC);

                    auto _fetchIntroAPI = GetProcAddress(_fetchBinary.Module, "KAPI_SubmitIntro");
                    auto _fetchConfigAPI = GetProcAddress(_fetchBinary.Module, "KAPI_SubmitConfig");
                    auto _fetchLabelsAPI = GetProcAddress(_fetchBinary.Module, "KAPI_BinaryLabels");
                    auto _fetchCommandAPI = GetProcAddress(_fetchBinary.Module, "KAPI_RegisterCommand");

                    if (_fetchLabelsAPI)
                    {
                        auto _fetchLabelsPtr = *reinterpret_cast<char**>(_fetchLabelsAPI);
                        auto _fetchLabelsStr = string(_fetchLabelsPtr);

                        size_t _fetchLabelPos = _fetchLabelsStr.find('|');

                        while (_fetchLabelPos != std::string::npos)
                        {
                            auto _fetchCurrLabel = _fetchLabelsStr.substr(0, _fetchLabelPos);

                            if (PROCESS_LABELS.find(_fetchCurrLabel) != PROCESS_LABELS.end())
                                goto FREE_BINARY;

                            PROCESS_LABELS.insert(_fetchCurrLabel);
                            _fetchLabelsStr.erase(0x00, _fetchLabelPos + 0x01);

                            _fetchLabelPos = _fetchLabelsStr.find('|');
                        }

                        if (PROCESS_LABELS.find(_fetchLabelsStr) != PROCESS_LABELS.end())
                            goto FREE_BINARY;

                        PROCESS_LABELS.insert(_fetchLabelsStr);
                    }

                    if (_fetchIntroAPI)
                    {
                        auto& _fetchIntroList = Title::NewGame::Children;

                        auto _fetchIntroPtr = reinterpret_cast<char* (*)()>(_fetchIntroAPI)();
                        auto _fetchCount = *_fetchIntroPtr;

                        for (auto _currEntry = 0x00, _childOffset = 0x00; _currEntry < _fetchCount; _currEntry++)
                        {
                            auto _fetchEntry = reinterpret_cast<Title::NewGame::Entry*>(_fetchIntroPtr + 0x04 + sizeof(Title::NewGame::Entry) * _currEntry + sizeof(Title::NewGame::Entry) * _childOffset);
                            auto _fetchChild = _fetchEntry->Child;

                            auto _isFakePred = [_fetchFake](short _fetchId) { return YS::MESSAGE::GetData(_fetchId) == _fetchFake; };
                            auto _isExistPred = [_fetchEntry](Title::NewGame::Entry _checkEntry) { return _checkEntry.TitleID == _fetchEntry->TitleID; };

                            auto _isSelectorFake = any_of(_fetchEntry->SelectorIDs, _fetchEntry->SelectorIDs + _fetchEntry->Count, _isFakePred);
                            auto _isHelpMsgFake = any_of(_fetchEntry->HelpMessageIDs, _fetchEntry->HelpMessageIDs + _fetchEntry->Count, _isFakePred);

                            auto _isTitleFake = YS::MESSAGE::GetData(_fetchEntry->TitleID) == _fetchFake;

                            if (_isTitleFake || _isSelectorFake || _isHelpMsgFake)
                                goto FREE_BINARY;

                            auto _fetchExist = ranges::find_if(_fetchIntroList, _isExistPred);

                            if (_fetchExist != _fetchIntroList.end())
                                *_fetchExist = *_fetchEntry;

                            else
                                _fetchIntroList.push_back(*_fetchEntry);

                            while (_fetchChild)
                            {
                                auto _fetchIndex = _fetchIntroList.size() - 0x01;

                                _fetchIntroList.push_back(*_fetchChild);
                                _fetchIntroList[_fetchIndex].Child = &_fetchIntroList[_fetchIndex + 0x01];

                                _fetchEntry = _fetchChild;
                                _fetchChild = _fetchEntry->Child;

                                _childOffset++;
                            }
                        }
                    }

                    if (_fetchConfigAPI)
                    {
                        auto& _fetchConfigList = Tz::CmConfig::Children;

                        auto _fetchConfigPtr = reinterpret_cast<char* (*)()>(_fetchConfigAPI)();
                        auto _fetchCount = *_fetchConfigPtr;

                        for (auto _currEntry = 0x00, _childOffset = 0x00; _currEntry < _fetchCount; _currEntry++)
                        {
                            auto _fetchEntry = reinterpret_cast<Tz::CmConfig::Entry*>(_fetchConfigPtr + 0x04 + sizeof(Tz::CmConfig::Entry) * _currEntry + sizeof(Tz::CmConfig::Entry) * _childOffset);
                            auto _fetchChild = _fetchEntry->Child;

                            auto _isFakePred = [_fetchFake](short _fetchId) { return YS::MESSAGE::GetData(_fetchId) == _fetchFake; };
                            auto _isExistPred = [_fetchEntry](Tz::CmConfig::Entry _checkEntry) { return _checkEntry.TitleID == _fetchEntry->TitleID; };

                            auto _isSelectorFake = any_of(_fetchEntry->SelectorIDs, _fetchEntry->SelectorIDs + _fetchEntry->Count, _isFakePred);
                            auto _isHelpMsgFake = any_of(_fetchEntry->HelpMessageIDs, _fetchEntry->HelpMessageIDs + _fetchEntry->Count, _isFakePred);

                            auto _isTitleFake = YS::MESSAGE::GetData(_fetchEntry->TitleID) == _fetchFake;

                            if (_isTitleFake || _isSelectorFake || _isHelpMsgFake)
                                goto FREE_BINARY;

                            auto _fetchExist = ranges::find_if(_fetchConfigList, _isExistPred);

                            if (_fetchExist != _fetchConfigList.end())
                                *_fetchExist = *_fetchEntry;

                            else
                                _fetchConfigList.insert(_fetchConfigList.end() - 0x03, *_fetchEntry);

                            while (_fetchChild)
                            {
                                auto _fetchIndex = _fetchConfigList.size() - 0x01;

                                _fetchConfigList.insert(_fetchConfigList.end() - 0x03, *_fetchChild);
                                _fetchConfigList[_fetchIndex].Child = &_fetchConfigList[_fetchIndex + 0x01];

                                _fetchEntry = _fetchChild;
                                _fetchChild = _fetchEntry->Child;

                                _childOffset++;
                            }
                        }
                    }

                    if (_fetchCommandAPI)
                    {
                        auto& _fetchCommandList = YS::SORA::REGISTER_COMMAND;

                        auto _fetchCommandPtr = reinterpret_cast<char* (*)()>(_fetchCommandAPI)();
                        auto _fetchCount = *_fetchCommandPtr;

                        for (auto _currEntry = 0x00; _currEntry < _fetchCount; _currEntry++)
                        {
                            auto _fetchId = *reinterpret_cast<short*>(_fetchCommandPtr + 0x04 + 0x0A * _currEntry);
                            auto _fetchExecute = *reinterpret_cast<void(**)(short*)>(_fetchCommandPtr + 0x04 + 0x0A * _currEntry + 0x02);

                            auto _isExistPred = [_fetchId](YS::SORA::COMMAND_INFO _checkEntry) { return _checkEntry.ID == _fetchId; };
                            auto _isExistFetch = any_of(_fetchCommandList.begin(), _fetchCommandList.end(), _isExistPred);

                            if (_isExistFetch)
                                goto FREE_BINARY;

                            auto _fetchEntry = YS::SORA::COMMAND_INFO { _fetchBinary.Module, _fetchId, _fetchExecute };
                            _fetchCommandList.push_back(_fetchEntry);
                        }
                    }

                    if (REROUTE_LIST.contains(_fetchBinary.Name))
                    {
                        for (auto _rerouteEntry : REROUTE_LIST[_fetchBinary.Name])
                        {
                            REROUTE_INFO _fetchInfo;

                            auto _fetchName = _rerouteEntry.first;
                            auto _fetchSource = _rerouteEntry.second;

                            if (find_if(PROCESS_FUNCTIONS.begin(), PROCESS_FUNCTIONS.end(), [_fetchName](REROUTE_INFO x) { return x.MangledName == _fetchName; }) != PROCESS_FUNCTIONS.end())
                                continue;

                            auto _fetchTarget = *reinterpret_cast<unsigned char**>(GetProcAddress(MAIN_MODULE, _fetchName.c_str()));

                            if (*_fetchTarget == 0xE9)
                                _fetchTarget = FetchDisplacement(_fetchTarget);

                            unsigned long _oldProtect = NULL;
                            VirtualProtect(_fetchTarget, 0x10, PAGE_EXECUTE_READWRITE, &_oldProtect);

                            _fetchInfo.MangledName = _fetchName;
                            _fetchInfo.Module = _fetchBinary.Module;

                            for (auto _currPtr = _fetchTarget; _currPtr < moduleEnd; _currPtr++)
                            {
                                if (*_currPtr == 0xC3)
                                {
                                    auto _isProper = true;

                                    auto _fetchInteger = reinterpret_cast<long long>(_currPtr);
                                    auto _fetchAligned = reinterpret_cast<unsigned char*>((_fetchInteger & ~0x0F) + (_fetchInteger & 0x0F));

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
                                        _fetchInfo.OriginalData = vector<unsigned char>(_fetchAligned - _fetchTarget);
                                        memcpy(_fetchInfo.OriginalData.data(), _fetchTarget, _fetchAligned - _fetchTarget);

                                        memset(_fetchTarget, 0x90, _fetchAligned - _fetchTarget);
                                    }
                                    break;
                                }
                            }

                            if (_fetchInfo.OriginalData.size() == 0x00)
                            {
                                _fetchInfo.OriginalData = vector<unsigned char>(0x10);
                                memcpy(_fetchInfo.OriginalData.data(), _fetchTarget, 0x10);
                            }

                            _fetchInfo.Destination = reinterpret_cast<void* (*)(void*, void*, void*, void*)>(_fetchSource);
                            _fetchInfo.Source = reinterpret_cast<void* (*)(void*, void*, void*, void*)>(_fetchTarget);

                            PROCESS_FUNCTIONS.push_back(_fetchInfo);

                            char* _allocRoute = reinterpret_cast<char*>(VirtualAlloc(nullptr, 0x40, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));

                            *reinterpret_cast<int*>(_allocRoute) = 0x28EC8348;

                            *reinterpret_cast<short*>(_allocRoute + 0x04) = 0xB848;
                            *reinterpret_cast<REROUTE_INFO**>(_allocRoute + 0x06) = &PROCESS_FUNCTIONS.back();

                            *reinterpret_cast<int*>(_allocRoute + 0x0E) = 0x24448948;
                            *reinterpret_cast<char*>(_allocRoute + 0x12) = 0x20;

                            *reinterpret_cast<short*>(_allocRoute + 0x13) = 0xB848;
                            *reinterpret_cast<void**>(_allocRoute + 0x15) = &handle_reroute;

                            *reinterpret_cast<short*>(_allocRoute + 0x1D) = 0xD0FF;

                            *reinterpret_cast<int*>(_allocRoute + 0x1F) = 0x28C48348;
                            *reinterpret_cast<char*>(_allocRoute + 0x23) = 0xC3;

                            *reinterpret_cast<short*>(_fetchTarget) = 0x25FF;
                            *reinterpret_cast<int*>(_fetchTarget + 0x02) = 0x00000000;
                            *reinterpret_cast<void**>(_fetchTarget + 0x06) = _allocRoute;
                            *reinterpret_cast<char*>(_fetchTarget + 0x0E) = 0xC3;
                        }
                    }
                }
            }

            TASK_MANAGER::create_thread(*Axa::MyApp::SystemTask, 0x00, 5000, task_exec);

            IS_INIT = true;
        }
    }
}