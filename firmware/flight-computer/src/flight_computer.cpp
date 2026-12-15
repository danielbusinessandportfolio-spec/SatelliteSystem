#include "satellite/flight_computer.hpp"

namespace satellite {

void FlightComputer::setMode(protocol::FlightMode mode) noexcept {
    telemetry_.mode = mode;
}

void FlightComputer::update(
    std::uint32_t elapsedMs,
    protocol::SensorSnapshot sensors
) noexcept {
    telemetry_.uptimeMs += elapsedMs;
    ++telemetry_.sequence;
    telemetry_.sensors = sensors;
}

const protocol::TelemetryFrame& FlightComputer::telemetry() const noexcept {
    return telemetry_;
}

} // namespace satellite
