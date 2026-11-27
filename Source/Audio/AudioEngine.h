#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
// Moteur temps-réel : graph audio, processBlock (Phase 1 : stub)
class AudioEngine { public: void prepare(double sr, int bs); void process(juce::AudioBuffer<float>& b); };
