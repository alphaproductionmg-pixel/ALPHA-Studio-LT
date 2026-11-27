#include "DeviceManager.h"
juce::String AlphaDeviceManager::selectPreferredDeviceType(juce::AudioDeviceManager& manager)
{
    auto types = manager.getAvailableDeviceTypes();
    for (auto* t : types) if (t->getTypeName().containsIgnoreCase("ASIO")) return t->getTypeName();
    for (auto* t : types) if (t->getTypeName().containsIgnoreCase("DirectSound")) return t->getTypeName();
    return types.isEmpty() ? "" : types.getFirst()->getTypeName();
}
