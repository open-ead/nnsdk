/**
 * @brief Audio implementation.
 */

#pragma once

#include <nn/os.h>

#include <nn/audio/audio_Adpcm.h>
#include <nn/audio/audio_AudioRendererTypes.h>
#include <nn/audio/audio_Common.h>
#include <nn/audio/audio_EffectTypes.h>
#include <nn/audio/audio_FinalMixTypes.h>
#include <nn/audio/audio_MemoryPoolTypes.h>
#include <nn/audio/audio_PerformanceMetrics.h>
#include <nn/audio/audio_PerformanceMetricsTypes.h>
#include <nn/audio/audio_SampleFormat.h>
#include <nn/audio/audio_SinkTypes.h>
#include <nn/audio/audio_SubMixTypes.h>
#include <nn/audio/audio_VoiceTypes.h>
#include <nn/audio/audio_WaveBuffer.h>

namespace nn::audio {
// Common audio
void AcquireAudioDeviceSwitchNotification(nn::os::SystemEvent* event);
int32_t ListAudioDeviceName(nn::audio::AudioDeviceName* buffer, int32_t bufferCount);
Result SetAudioDeviceOutputVolume(nn::audio::AudioDeviceName const* device, float volume);
uint32_t GetActiveChannelCount();

// Audio Renderer base APIs
void InitializeAudioRendererParameter(nn::audio::AudioRendererParameter* inParameter);
bool IsValidAudioRendererParameter(nn::audio::AudioRendererParameter const& inParameter);
size_t GetAudioRendererWorkBufferSize(nn::audio::AudioRendererParameter const& inParameter);
size_t GetAudioRendererConfigWorkBufferSize(nn::audio::AudioRendererParameter const& inParameter);
Result InitializeAudioRendererConfig(nn::audio::AudioRendererConfig* outConfig,
                                     nn::audio::AudioRendererParameter const& inParameter,
                                     void* buffer, size_t bufferSize);
Result OpenAudioRenderer(nn::audio::AudioRendererHandle* outHandle,
                         nn::audio::AudioRendererParameter const& inParameter, void* workBuffer,
                         size_t workBufferSize);
Result OpenAudioRenderer(nn::audio::AudioRendererHandle* outHandle, os::SystemEvent* systemEvent,
                         const nn::audio::AudioRendererParameter& inParameter, void* workBuffer,
                         size_t workBufferSize);
void CloseAudioRenderer(nn::audio::AudioRendererHandle handle);
Result StartAudioRenderer(nn::audio::AudioRendererHandle handle);
Result StopAudioRenderer(nn::audio::AudioRendererHandle handle);
Result RequestUpdateAudioRenderer(nn::audio::AudioRendererHandle handle,
                                  nn::audio::AudioRendererConfig const* config);
Result ExecuteAudioRendererRendering(nn::audio::AudioRendererHandle handle);
Result SetAudioRendererRenderingTimeLimit(nn::audio::AudioRendererHandle handle,
                                          int32_t limitPercent);
int32_t GetAudioRendererRenderingTimeLimit(nn::audio::AudioRendererHandle handle);

// Audio Renderer MemoryPool APIs
bool IsMemoryPoolAttached(nn::audio::MemoryPoolType const* pool);
bool RequestAttachMemoryPool(nn::audio::MemoryPoolType* pool);
bool RequestDetachMemoryPool(nn::audio::MemoryPoolType* pool);
bool AcquireMemoryPool(nn::audio::AudioRendererConfig* config, nn::audio::MemoryPoolType* outPool,
                       void* address, size_t size);
void ReleaseMemoryPool(nn::audio::AudioRendererConfig* config, nn::audio::MemoryPoolType* pool);
void* GetMemoryPoolAddress(nn::audio::MemoryPoolType const* pool);
size_t GetMemoryPoolSize(nn::audio::MemoryPoolType const* pool);
MemoryPoolType::State GetMemoryPoolState(const nn::audio::MemoryPoolType* pool);

// Audio Renderer Delay APIs
size_t GetRequiredBufferSizeForDelay(nn::TimeSpan delayTime, int32_t sampleRate,
                                     int32_t channelCount);
Result AddDelay(nn::audio::AudioRendererConfig* param_1, nn::audio::DelayType* delay, void* buffer,
                size_t bufferSize, nn::audio::FinalMixType* mix, nn::TimeSpan delayTimeMax,
                int32_t channelCount);
Result AddDelay(nn::audio::AudioRendererConfig* config, nn::audio::DelayType* delay, void* buffer,
                size_t bufferSize, nn::audio::SubMixType* mix, nn::TimeSpan delayTimeMax,
                int32_t channelCount);
void RemoveDelay(nn::audio::AudioRendererConfig* config, nn::audio::DelayType* delay,
                 nn::audio::FinalMixType* mix);
void RemoveDelay(nn::audio::AudioRendererConfig* config, nn::audio::DelayType* delay,
                 nn::audio::SubMixType* mix);
bool IsDelayRemovable(const nn::audio::DelayType* delay);
bool IsDelayEnabled(const nn::audio::DelayType* delay);
void GetDelayInputOutput(const nn::audio::DelayType* delay, int8_t* input, int8_t* output,
                         int32_t inputCount, int32_t outputCount);
void SetDelayInputOutput(nn::audio::DelayType* delay, const int8_t* input, const int8_t* output,
                         int32_t count);
TimeSpan GetDelayTimeMax(const nn::audio::DelayType* delay);
TimeSpan GetDelayTime(const nn::audio::DelayType* delay);
void SetDelayTime(nn::audio::DelayType* delay, TimeSpan delayTime);
int32_t GetDelayChannelCountMax(const nn::audio::DelayType* delay);
float GetDelayFeedbackGain(const nn::audio::DelayType* delay);
void SetDelayFeedbackGain(nn::audio::DelayType* delay, float feedbackGain);
float GetDelayDryGain(const nn::audio::DelayType* delay);
void SetDelayDryGain(nn::audio::DelayType* delay, float dryGain);
float GetDelayInGain(const nn::audio::DelayType* delay);
void SetDelayInGain(nn::audio::DelayType* delay, float inGain);
float GetDelayChannelSpread(const nn::audio::DelayType* delay);
void SetDelayChannelSpread(nn::audio::DelayType* delay, float channelSpread);
float GetDelayLowPassAmount(const nn::audio::DelayType* delay);
void SetDelayLowPassAmount(nn::audio::DelayType* delay, float lowPassAmount);
void SetDelayEnabled(nn::audio::DelayType* delay, bool isEnabled);

// Audio Renderer Effect APIs
size_t GetRequiredBufferSizeForAuxSendReturnBuffer(nn::audio::AudioRendererParameter const* config,
                                                   int32_t mixBufferFrameCount,
                                                   int32_t channelCount);
Result AddAux(nn::audio::AudioRendererConfig* config, nn::audio::AuxType* aux,
              nn::audio::FinalMixType* mix, void* sendBuffer, void* returnBuffer,
              size_t bufferSize);
Result AddAux(nn::audio::AudioRendererConfig* config, nn::audio::AuxType* aux,
              nn::audio::SubMixType* mix, void* sendBuffer, void* returnBuffer, size_t bufferSize);
void RemoveAux(nn::audio::AudioRendererConfig* config, nn::audio::AuxType* aux,
               nn::audio::FinalMixType* mix);
void RemoveAux(nn::audio::AudioRendererConfig* config, nn::audio::AuxType* aux,
               nn::audio::SubMixType* mix);
void SetAuxEnabled(nn::audio::AuxType* aux, bool enable);
void SetAuxInputOutput(nn::audio::AuxType* aux, int8_t const* input, int8_t const* output,
                       int32_t count);
bool IsAuxRemovable(const nn::audio::AuxType* aux);
int32_t GetAuxSampleCount(nn::audio::AuxType const* aux);
int32_t GetAuxSampleRate(nn::audio::AuxType const* aux);
int32_t ReadAuxSendBuffer(nn::audio::AuxType* aux, int32_t* buffer, int32_t count);
int32_t WriteAuxReturnBuffer(nn::audio::AuxType* aux, int32_t const* buffer, int32_t count);

// Audio Renderer Performance APIs
size_t
GetRequiredBufferSizeForPerformanceFrames(nn::audio::AudioRendererParameter const& inParameter);
void* SetPerformanceFrameBuffer(nn::audio::AudioRendererConfig* config, void* buffer,
                                size_t bufferSize);

// Audio Renderer Sink APIs
Result AddDeviceSink(nn::audio::AudioRendererConfig* config, nn::audio::DeviceSinkType* sink,
                     nn::audio::FinalMixType* mix, int8_t const* input, int32_t inputCount,
                     char const* deviceName);
void RemoveDeviceSink(nn::audio::AudioRendererConfig* config, nn::audio::DeviceSinkType* sink,
                      nn::audio::FinalMixType* mix);
uint32_t GetSinkNodeId(nn::audio::DeviceSinkType const* sink);

void SetDownMixParameter(DeviceSinkType* sink,
                         const DeviceSinkType::DownMixParameter* downMixParameter);
void SetDownMixParameterEnabled(DeviceSinkType* sink, bool isEnabled);

Result AddCircularBufferSink(nn::audio::AudioRendererConfig* config,
                             nn::audio::CircularBufferSinkType* sink, nn::audio::FinalMixType* mix,
                             int8_t const* input, int32_t inputCount, void* buffer,
                             size_t bufferSize, nn::audio::SampleFormat sampleFormat);
void RemoveCircularBufferSink(nn::audio::AudioRendererConfig* config,
                              nn::audio::CircularBufferSinkType* sink,
                              nn::audio::FinalMixType* mix);
size_t ReadCircularBufferSink(nn::audio::CircularBufferSinkType* sink, void* buffer,
                              size_t buffer_size);
uint32_t GetSinkNodeId(nn::audio::CircularBufferSinkType const* sink);
size_t
GetRequiredBufferSizeForCircularBufferSink(nn::audio::AudioRendererParameter const* inParameter,
                                           int32_t inputCount, int32_t frameCount,
                                           nn::audio::SampleFormat sampleFormat);

// Audio Renderer Mix APIs
bool AcquireFinalMix(nn::audio::AudioRendererConfig* config, nn::audio::FinalMixType* mix,
                     int32_t bufferCount);
bool AcquireSubMix(nn::audio::AudioRendererConfig* config, nn::audio::SubMixType* mix,
                   int32_t sampleRate, int32_t bufferCount);
void ReleaseSubMix(nn::audio::AudioRendererConfig* config, nn::audio::SubMixType* mix);
void ReleaseFinalMix(nn::audio::AudioRendererConfig* config, nn::audio::FinalMixType* mix);
void SetSubMixDestination(nn::audio::AudioRendererConfig* config, nn::audio::SubMixType* source,
                          nn::audio::FinalMixType* destination);
void SetSubMixDestination(nn::audio::AudioRendererConfig* config, nn::audio::SubMixType* source,
                          nn::audio::SubMixType* destination);
void SetSubMixVolume(nn::audio::SubMixType* source, float volume);
void SetSubMixMixVolume(nn::audio::SubMixType* source, nn::audio::FinalMixType* destination,
                        float volume, int32_t sourceIndex, int32_t destinationIndex);
void SetSubMixMixVolume(nn::audio::SubMixType* source, nn::audio::SubMixType* destination,
                        float volume, int32_t sourceIndex, int32_t destinationIndex);
uint32_t GetSubMixNodeId(nn::audio::SubMixType const* mix);

// Audio Renderer Voice APIs
bool AcquireVoiceSlot(nn::audio::AudioRendererConfig* config, nn::audio::VoiceType* voice,
                      int32_t sampleRate, int32_t channelCount,
                      nn::audio::SampleFormat sampleFormat, int32_t priority, void const* buffer,
                      size_t bufferSize);
void ReleaseVoiceSlot(nn::audio::AudioRendererConfig* config, nn::audio::VoiceType* voice);
bool IsVoiceValid(nn::audio::VoiceType const* voice);
bool IsVoiceDroppedFlagOn(nn::audio::VoiceType const* voice);
void ResetVoiceDroppedFlag(nn::audio::VoiceType* voice);
void SetVoiceDestination(nn::audio::AudioRendererConfig* config, nn::audio::VoiceType* voice,
                         nn::audio::FinalMixType* mix);
void SetVoiceDestination(nn::audio::AudioRendererConfig* config, nn::audio::VoiceType* voice,
                         nn::audio::SubMixType* mix);
void SetVoiceVolume(nn::audio::VoiceType* config, float volume);
void SetVoicePitch(nn::audio::VoiceType* config, float pitch);
void SetVoicePlayState(nn::audio::VoiceType* voice, nn::audio::VoiceType::PlayState state);
void SetVoicePriority(nn::audio::VoiceType* voice, int32_t priority);
void SetVoiceBiquadFilterParameter(nn::audio::VoiceType* voice, int32_t index,
                                   nn::audio::BiquadFilterParameter const& biquadFilterParameter);
void SetVoiceMixVolume(nn::audio::VoiceType* voice, nn::audio::FinalMixType* mix, float volume,
                       int sourceIndex, int destinationIndex);
void SetVoiceMixVolume(nn::audio::VoiceType* voice, nn::audio::SubMixType* mix, float volume,
                       int sourceIndex, int destinationIndex);
nn::audio::VoiceType::PlayState GetVoicePlayState(nn::audio::VoiceType const* voice);
int32_t GetVoicePriority(nn::audio::VoiceType const* voice);
int64_t GetVoicePlayedSampleCount(nn::audio::VoiceType const* voice);
uint32_t GetVoiceNodeId(nn::audio::VoiceType const* voice);
bool AppendWaveBuffer(nn::audio::VoiceType* voice, nn::audio::WaveBuffer const* waveBuffer);
nn::audio::WaveBuffer* GetReleasedWaveBuffer(nn::audio::VoiceType* voice);
}  // namespace nn::audio
