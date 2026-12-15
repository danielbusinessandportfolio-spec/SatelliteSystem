#pragma once

#include <cstdint>

namespace satellite::protocol {

enum class FlightMode : std::uint8_t {
    Safe = 0,
    Standby = 1
};

struct SensorSnapshot {
    float busVoltageV = 0.0F;
    float temperatureC = 0.0F;
};

struct TelemetryFrame {
    std::uint32_t sequence = 0;
    std::uint32_t uptimeMs = 0;
    FlightMode mode = FlightMode::Safe;
    SensorSnapshot sensors{};
};

} // namespace satellite::protocol
