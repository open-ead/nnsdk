#pragma once

#include <nn/os/os_NativeHandleTypes.h>
#include <nn/util/util_TypedStorage.h>

namespace nn::os::detail {

class MultiWaitObjectList;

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

}  // namespace nn::os::detail
