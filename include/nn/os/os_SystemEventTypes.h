#pragma once

#include <nn/os/detail/os_InterProcessEventType.h>
#include <nn/os/os_Event.h>

namespace nn::os {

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
