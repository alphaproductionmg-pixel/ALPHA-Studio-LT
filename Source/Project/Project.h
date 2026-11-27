#pragma once
#include <juce_core/juce_core.h>
#include "../Core/Types.h"
// Projet .alpha : sauvegarde / chargement (Phase 2)
// Versions (docs/16 §64.2) : nouvelle version Ctrl/Cmd+Alt/Opt+S, Revert, Backup Project, sauvegardes auto
class Project { public: juce::String name = "Sans titre"; TempoInfo tempo; bool save(const juce::File& f); bool load(const juce::File& f); };
