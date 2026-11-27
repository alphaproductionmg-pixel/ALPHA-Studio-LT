#pragma once
#include <juce_core/juce_core.h>
#include "../Core/Types.h"
// 15 types de pistes Cubase (docs/15-PISTES.md §58)
// VCA (Pro) : controle Link Group sans audio | Folder : conteneur organisationnel
// ExternalInstrument (Pro) : materiel via VST Connections, rendu temps reel
enum class TrackType { Audio, Instrument, Sampler, MIDI, Group, FXChannel, VCA, Folder, Marker, Arranger, Chord, Tempo, TimeSignature, Ruler, ExternalInstrument };
class Track { public: TrackId id = 0; TrackType type = TrackType::Audio; juce::String name; float volume = 1.0f; float pan = 0.0f; bool mute = false, solo = false; };
