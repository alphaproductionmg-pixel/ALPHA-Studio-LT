#pragma once
#include <juce_audio_devices/juce_audio_devices.h>
// Windows : ASIO > DirectSound. Linux : JACK > PipeWire > ALSA.
class AlphaDeviceManager {
public:
    static juce::String selectPreferredDeviceType(juce::AudioDeviceManager& manager);
};
