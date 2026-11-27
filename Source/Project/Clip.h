#pragma once
#include <juce_core/juce_core.h>
#include "../Core/Types.h"
class Clip { public: ClipId id = 0; TrackId trackId = 0; double startTime = 0.0, length = 0.0; bool muted = false; };
