#pragma once

#include <module_mgr.h>

#include <kingdom2/rikeda/pax.h>
#include <kingdom2/pc/converter.h>
#include <kingdom2/yasui/libys/limit.h>

extern "C"
{
    namespace YS
    {
        class __declspec(dllexport) VM
        {
            public:
            static int trap_obj_get_entry_id(int* bdvalue)
            {
                auto _fetchEndPtr = reinterpret_cast<char*>(moduleEnd);

                if (!bdvalue || bdvalue > (int*)_fetchEndPtr || *bdvalue == 0x00 || *bdvalue == UINT32_MAX)
                    return 0x00;

                auto _fetchObjectPtr = PC::CONVERTER::INTPTR_TO_POINTER(*bdvalue);

                if (!_fetchObjectPtr || _fetchObjectPtr > _fetchEndPtr)
                    return 0x00;

                auto _fetchObjectActual = *reinterpret_cast<int*>(_fetchObjectPtr + 0x04);

                if (_fetchObjectActual == 0x00 || _fetchObjectActual == UINT32_MAX)
                    return 0x00;

                auto _acutalObjectPtr = PC::CONVERTER::INTPTR_TO_POINTER(_fetchObjectActual);

                if (!_acutalObjectPtr || _acutalObjectPtr > _fetchEndPtr)
                    return 0x00;

                auto _fetchEntryPtr = PC::CONVERTER::INTPTR_TO_POINTER(*reinterpret_cast<int*>(_acutalObjectPtr + 0x08));
                auto _fetchEntryId = *reinterpret_cast<int*>(_fetchEntryPtr);

                *bdvalue = _fetchEntryId;
                bdvalue[1] = 1414416704;

                return _fetchEntryId;
            };

            static int trap_obj_effect_start_bind(int* bdvalue)
            {
                auto _fetchEndPtr = reinterpret_cast<char*>(moduleEnd);

                auto _id = bdvalue[2];
                auto _flag = bdvalue[4];
                auto _priority = bdvalue[6];

                auto _fetchArg1 = *bdvalue;

                if (_fetchArg1 == 0x00 || _fetchArg1 == UINT32_MAX)
                    return 0x00;

                auto _objectPtr = PC::CONVERTER::INTPTR_TO_POINTER(_fetchArg1);

                if (!_objectPtr || _objectPtr > _fetchEndPtr)
                    return 0x00;

                auto _fetchArg2 = *reinterpret_cast<int*>(_objectPtr + 0x04);

                if (_fetchArg2 == 0x00 || _fetchArg2 == UINT32_MAX)
                    return 0x00;

                auto _objectActual = PC::CONVERTER::INTPTR_TO_POINTER(_fetchArg2);

                if (!_objectActual || _objectActual > _fetchEndPtr)
                    return 0x00;

                auto _fetchPAX = reinterpret_cast<char*>(_objectActual + 0x80);

                if (!_fetchPAX)
                    return 0x00;

                if (*reinterpret_cast<uint64_t*>(_fetchPAX) == 0x00)
                    return 0x00;

                auto _paxReturn = ryj::PAX::start(_fetchPAX, _id, _flag, 0x01, _priority, _objectActual);
                auto _dwordReturn = PC::CONVERTER::POINTER_TO_INTPTR(_paxReturn);

                *bdvalue = _dwordReturn;
                bdvalue[1] = 1380204864;

                return _dwordReturn;
            };

            static int trap_obj_effect_start_bind_other(int* bdvalue)
            {
                auto _fetchEndPtr = reinterpret_cast<char*>(moduleEnd);

                auto _id = bdvalue[2];
                auto _targetObj = bdvalue[4];
                auto _flag = bdvalue[6];
                auto _priority = bdvalue[8];

                if (*bdvalue == 0x00 || *bdvalue == UINT32_MAX)
                    return 0x00;

                if (_targetObj == 0x00 || _targetObj == UINT32_MAX)
                    return 0x00;

                auto _objectPtr = PC::CONVERTER::INTPTR_TO_POINTER(*bdvalue);
                auto _targetObjectPtr = PC::CONVERTER::INTPTR_TO_POINTER(_targetObj);

                if (!_objectPtr || _objectPtr > _fetchEndPtr || !_targetObjectPtr || _targetObjectPtr > _fetchEndPtr)
                    return 0x00;

                auto _fetchActual = *reinterpret_cast<int*>(_objectPtr + 0x04);
                auto _fetchTargetActual = *reinterpret_cast<int*>(_targetObjectPtr + 0x04);

                if (_fetchActual == 0x00 || _fetchActual == UINT32_MAX || _fetchTargetActual == 0x00 || _fetchTargetActual == UINT32_MAX)
                    return 0x00;

                auto _objectActual = PC::CONVERTER::INTPTR_TO_POINTER(_fetchActual);
                auto _targetObjectActual = PC::CONVERTER::INTPTR_TO_POINTER(_fetchTargetActual);

                if (!_objectActual || _objectActual > _fetchEndPtr || !_targetObjectActual || _targetObjectActual > _fetchEndPtr)
                    return 0x00;

                auto _fetchPAX = reinterpret_cast<char*>(_objectActual + 0x80);

                if (!_fetchPAX)
                    return 0x00;

                if (*reinterpret_cast<uint64_t*>(_fetchPAX) == 0x00)
                    return 0x00;

                auto _paxReturn = ryj::PAX::start(_fetchPAX, _id, _flag, 0x01, _priority, _targetObjectActual);
                auto _dwordReturn = PC::CONVERTER::POINTER_TO_INTPTR(_paxReturn);

                *bdvalue = _dwordReturn;
                bdvalue[1] = 1380204864;

                return _dwordReturn;
            };

            static int trap_limit_motion_start(int* bdvalue)
            {
                auto _fetchEndPtr = reinterpret_cast<char*>(moduleEnd);

                auto _motionPtr = bdvalue[4];
                auto _targetObj = bdvalue[2];
                auto _targetLimit = bdvalue[0];

                if (*bdvalue == 0x00 || *bdvalue == UINT32_MAX)
                    return 0x00;

                if (_targetLimit == 0x00 || _targetLimit == UINT32_MAX)
                    return 0x00;

                if (_targetObj == 0x00 || _targetObj == UINT32_MAX)
                    return 0x00;

                if (_motionPtr == 0x00 || _motionPtr == UINT32_MAX)
                    return 0x00;

                auto _targetLimitPtr = PC::CONVERTER::INTPTR_TO_POINTER(_targetLimit);

                if (!_targetLimitPtr || _targetLimitPtr > _fetchEndPtr)
                    return 0x00;

                auto _targetObjectPtr = PC::CONVERTER::INTPTR_TO_POINTER(_targetObj);

                if (!_targetObjectPtr || _targetObjectPtr > _fetchEndPtr)
                    return 0x00;

                auto _motionQueuePtr = *reinterpret_cast<int*>(_targetObjectPtr + 0x04);

                if (_motionQueuePtr == 0x00 || _motionQueuePtr == UINT32_MAX)
                    return 0x00;

                auto _targetMotionQueuePtr = PC::CONVERTER::INTPTR_TO_POINTER(_motionQueuePtr);

                if (!_targetMotionQueuePtr || _targetMotionQueuePtr > _fetchEndPtr)
                    return 0x00;

                auto _dwordReturn = YS::LIMIT::motion_start(_targetLimitPtr, _targetMotionQueuePtr, _motionPtr, 0x00);

                *bdvalue = _dwordReturn;
                bdvalue[1] = 1414416704;

                return _dwordReturn;
            };
            
            private:

            static bool _init()
            {
                ReplaceFunction("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x48\x89\x7C\x24\x18\x41\x56\x48\x83\xEC\x30\x8B\x59\x18\x4C\x8B\xF1\x8B\x79\x10\x8B\x71\x08\x8B\x09\xE8\x00\x00\x00\x00\x8B\x48\x04", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxx", trap_obj_effect_start_bind);
                ReplaceFunction("\x40\x53\x48\x83\xEC\x20\x48\x8B\xD9\x8B\x09\xE8\x00\x00\x00\x00\x8B\x48\x04\xE8\x00\x00\x00\x00\x48\x8B\xC8\xE8\x00\x00\x00\x00\x89\x03\xC7\x43\x04\x40\x49\x4E\x54\x48\x83\xC4\x20\x5B\xC3\xCC\x48", "xxxxxxxxxxxx????xxxx????xxxx????xxxxxxxxxxxxxxxxx", trap_obj_get_entry_id);
                ReplaceFunction("\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10\x57\x48\x83\xEC\x30\x8B\x79\x10\x48\x8B\xF1\x0F\x29\x74\x24\x20\xF3\x0F\x10\x71\x18\x8B\x49\x08\xE8\x00\x00\x00\x00\x8B\x48\x04\xE8\x00\x00\x00\x00\x8B\x0E\x48\x8B\xD8\xE8\x00\x00\x00\x00\x0F\x28\xDE\x44\x8B\xC7\x48\x8B\xD3\x48\x8B\xC8", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxxx????xxxxxx????xxxxxxxxxxxx", trap_limit_motion_start);
                ReplaceFunction("\x48\x89\x5C\x24\x08\x48\x89\x6C\x24\x10\x48\x89\x74\x24\x18\x48\x89\x7C\x24\x20\x41\x56\x48\x83\xEC\x30\x4C\x8B\xF1\x8B\x49\x10\xE8\x00\x00\x00\x00\x8B\x48\x04\xE8\x00\x00\x00\x00\x41\x8B\x0E\x48\x8B\xD8\x41\x8B\x7E\x20\x41\x8B\x76\x18\x41\x8B\x6E\x08\xE8\x00\x00\x00\x00\x8B\x48\x04", "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx????xxxx????xxxxxxxxxxxxxxxxxxx????xxx", trap_obj_effect_start_bind_other);
                return true;
            }

            static inline bool _doInit = _init();
        };
    }
}