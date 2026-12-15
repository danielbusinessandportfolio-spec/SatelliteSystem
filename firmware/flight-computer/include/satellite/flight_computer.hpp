#pragma once

#include "satellite/protocol.hpp"

#include <cstdint>

namespace satellite {

class FlightComputer {
public:
    void setMode(protocol::FlightMode mode) noexcept;
    void update(std::uint32_t elapsedMs, protocol::SensorSnapshot sensors) noexcept;

    const protocol::TelemetryFrame& telemetry() const noexcept;

private:
    protocol::TelemetryFrame telemetry_{};
};

} // namespace satellite
