#pragma once

#include <ArduinoJson.h>
#include <cstdint>

namespace adversary::storage {

// Validate before narrowing to uint8_t. Keep the existing defaults for missing
// or malformed fields and preserve valid percentages between picker steps.
inline uint8_t readBrightness(JsonVariantConst value) {
    constexpr int minBrightness = 10;
    constexpr int maxBrightness = 100;
    constexpr int defaultBrightness = 100;
    const int percent = value | defaultBrightness;
    return percent >= minBrightness && percent <= maxBrightness
               ? static_cast<uint8_t>(percent)
               : defaultBrightness;
}

inline uint8_t readAlertsVolume(JsonVariantConst value) {
    constexpr int maxVolume = 100;
    constexpr int defaultVolume = 70;
    const int percent = value | defaultVolume;
    return percent >= 0 && percent <= maxVolume ? static_cast<uint8_t>(percent) : defaultVolume;
}

}  // namespace adversary::storage
