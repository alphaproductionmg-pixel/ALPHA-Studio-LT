#pragma once
#include <juce_core/juce_core.h>
// Play/Stop/Rec, boucle, métronome, localisateurs (Phase 1 : stub)
class Transport {
public:
    bool playing = false, recording = false, metronome = false, loop = false;
    double bpm = 120.0;
    void play() { playing = true; }
    void stop() { playing = false; }
};
