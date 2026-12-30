#pragma once

#include <nn/os/os_Event.h>
#include <nn/os/os_NativeHandleTypes.h>

namespace nn::os {

namespace detail {

struct InterProcessEventType {
    enum State {
        State_NotInitialized = 0,
        State_Initialized = 1,
    };

    util::TypedStorage<detail::MultiWaitObjectList, 16, 8> _multiWaitObjectList;
    bool _autoClear;
    uint8_t _state;
    bool _isReadableHandleManaged;
    bool _isWritableHandleManaged;
    NativeHandle _readableHandle;
    NativeHandle _writableHandle;
};
static_assert(sizeof(InterProcessEventType) == 0x20);

}  // namespace detail

struct SystemEventType {
    union {
        EventType _event;
        detail::InterProcessEventType _interProcessEvent;
    };

    enum State {
        State_NotInitialized = 0,
        State_InitializedAsEvent = 1,
        State_InitializedAsInterProcessEvent = 2,
    };
    uint8_t _state;
};
static_assert(sizeof(SystemEventType) == 0x30);

}  // namespace nn::os
