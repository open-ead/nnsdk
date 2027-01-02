#pragma once

#include <cstddef>

#include <nn/util.h>

#include <nn/audio/audio_BehaviorManager.h>
#include <nn/audio/audio_Common.h>
#include <nn/audio/audio_EffectManager.h>
#include <nn/audio/audio_MemoryPoolManager.h>
#include <nn/audio/audio_MixManager.h>
#include <nn/audio/audio_PerformanceBufferManager.h>
#include <nn/audio/audio_SinkManager.h>
#include <nn/audio/audio_SplitterInfoManager.h>
#include <nn/audio/audio_VoiceInfoManager.h>

namespace nn::audio {

enum AudioRendererRenderingDevice {
    AudioRendererRenderingDevice_AudioCoprocessor,
    AudioRendererRenderingDevice_Cpu,
};

enum AudioRendererExecutionMode {
    AudioRendererExecutionMode_AutoExecution,
    AudioRendererExecutionMode_ManualExecution,
};

struct AudioRendererHandle {
    void* _handle;
    // XXX: Might be inaccurate. _context gets added sometime after S2 1.6.0 and before SMO 3.5.1
#if NN_SDK_VER >= NN_MAKE_VER(2, 0, 0)
    void* _context;
#endif
};
#if NN_SDK_VER < NN_MAKE_VER(2, 0, 0)
static_assert(sizeof(AudioRendererHandle) == 0x8);
#else
static_assert(sizeof(AudioRendererHandle) == 0x10);
#endif

struct AudioRendererParameter {
    int32_t sampleRate;
    int32_t sampleCount;
    int32_t mixBufferCount;
    int32_t subMixCount;
    int32_t voiceCount;
    int32_t sinkCount;
    int32_t effectCount;
    int32_t performanceFrameCount;
    bool isVoiceDropEnabled;
    int32_t splitterCount;
    int32_t splitterSendChannelCount;
    AudioRendererRenderingDevice renderingDevice;
    AudioRendererExecutionMode executionMode;
    uint32_t _magic;

    static const int32_t MixBufferCountMax = 256;
    static const int32_t SubMixCountMax = 256;
    static const int32_t VoiceCountMax = 1024;
    static const int32_t SinkCountMax = 256;
    static const int32_t EffectCountMax = 256;
    static const int32_t PerformanceFrameCountMax = 4096;
    static const int32_t SplitterCountMax = 256;
};
static_assert(sizeof(AudioRendererParameter) == 0x38);

struct AudioRendererConfig {
    VoiceInfoManager* _pVoiceInfoManager;
    MixManager* _pMixManager;
    EffectManager* _pEffectManager;
    SinkManager* _pSinkManager;
    PerformanceBufferManager* _pPerformanceBufferManager;
    MemoryPoolManager* _pMemoryPoolManager;
    BehaviorManager* _pBehaviorManager;
    SplitterInfoManager* _pSplitterInfoManager;
    void* _pInParameter;
    size_t _pInParameterSize;
    void* _pOutStatus;
    size_t _pOutStatusSize;
    void* _pConfigBuffer;
    size_t _configBufferSize;
};
static_assert(sizeof(AudioRendererConfig) == 0x70);

}  // namespace nn::audio
