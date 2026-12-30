#pragma once

#include <nn/os/os_SystemEventTypes.h>

namespace nn::os {

void CreateSystemEvent(SystemEventType*, EventClearMode, bool);
void AttachSystemEvent(SystemEventType*, NativeHandle, bool, NativeHandle, bool, EventClearMode);
void AttachReadableHandleToSystemEvent(SystemEventType*, NativeHandle, bool, EventClearMode);
void AttachWritableHandleToSystemEvent(SystemEventType*, NativeHandle, bool, EventClearMode);
NativeHandle DetachReadableHandleOfSystemEvent(SystemEventType*);
NativeHandle DetachWritableHandleOfSystemEvent(SystemEventType*);
void DestroySystemEvent(SystemEventType*);
void WaitSystemEvent(SystemEventType*);
bool TryWaitSystemEvent(SystemEventType*);
bool TimedWaitSystemEvent(SystemEventType*, TimeSpan);
void SignalSystemEvent(SystemEventType*);
void ClearSystemEvent(SystemEventType*);
NativeHandle GetReadableHandleOfSystemEvent(SystemEventType*);
NativeHandle GetReadableHandleOfSystemEvent(const SystemEventType*);
NativeHandle GetWritableHandleOfSystemEvent(SystemEventType*);
NativeHandle GetWritableHandleOfSystemEvent(const SystemEventType*);

class SystemEvent {
    NN_NO_COPY(SystemEvent);
    NN_NO_MOVE(SystemEvent);

public:
    SystemEvent() { m_SystemEvent._state = SystemEventType::State_NotInitialized; }

    SystemEvent(EventClearMode clearMode, bool isInterProcess) {
        CreateSystemEvent(&m_SystemEvent, clearMode, isInterProcess);
    }

    SystemEvent(NativeHandle readableHandle, bool isReadableHandleManaged,
                NativeHandle writableHandle, bool isWritebleHandleManaged,
                EventClearMode clearMode) {
        Attach(readableHandle, isReadableHandleManaged, writableHandle, isWritebleHandleManaged,
               clearMode);
    }

    ~SystemEvent() {
        if (m_SystemEvent._state != SystemEventType::State_NotInitialized)
            DestroySystemEvent(&m_SystemEvent);
    }

    void Attach(NativeHandle readableHandle, bool isReadableHandleManaged,
                NativeHandle writableHandle, bool isWritebleHandleManaged,
                EventClearMode clearMode) {
        AttachSystemEvent(&m_SystemEvent, readableHandle, isReadableHandleManaged, writableHandle,
                          isWritebleHandleManaged, clearMode);
    }

    void AttachReadableHandle(NativeHandle readableHandle, bool isReadableHandleManaged,
                              EventClearMode clearMode) {
        AttachReadableHandleToSystemEvent(&m_SystemEvent, readableHandle, isReadableHandleManaged,
                                          clearMode);
    }

    void AttachWritableHandle(NativeHandle writableHandle, bool isWritebleHandleManaged,
                              EventClearMode clearMode) {
        AttachWritableHandleToSystemEvent(&m_SystemEvent, writableHandle, isWritebleHandleManaged,
                                          clearMode);
    }

    NativeHandle DetachReadableHandle() {
        return DetachReadableHandleOfSystemEvent(&m_SystemEvent);
    }

    NativeHandle DetachWritableHandle() {
        return DetachWritableHandleOfSystemEvent(&m_SystemEvent);
    }

    void Wait() { WaitSystemEvent(&m_SystemEvent); }

    bool TryWait() { return TryWaitSystemEvent(&m_SystemEvent); }

    bool TimedWait(TimeSpan timeSpan) { return TimedWaitSystemEvent(&m_SystemEvent, timeSpan); }

    void Signal() { SignalSystemEvent(&m_SystemEvent); }

    void Clear() { ClearSystemEvent(&m_SystemEvent); }

    NativeHandle GetReadableHandle() { return GetReadableHandleOfSystemEvent(&m_SystemEvent); }

    NativeHandle GetReadableHandle() const {
        return GetReadableHandleOfSystemEvent(&m_SystemEvent);
    }

    NativeHandle GetWritableHandle() { return GetWritableHandleOfSystemEvent(&m_SystemEvent); }

    NativeHandle GetWritableHandle() const {
        return GetWritableHandleOfSystemEvent(&m_SystemEvent);
    }

    operator SystemEventType&() { return m_SystemEvent; }
    operator const SystemEventType&() const { return m_SystemEvent; }

    SystemEventType* GetBase() { return &m_SystemEvent; }

private:
    SystemEventType m_SystemEvent;
};
}  // namespace nn::os
