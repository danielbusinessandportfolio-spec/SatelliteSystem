#include "satellite/protocol.hpp"

#include <iomanip>
#include <iostream>

int main() {
    const satellite::protocol::TelemetryFrame sample{
        1,
        1000,
        satellite::protocol::FlightMode::Standby,
        {7.40F, 21.0F}
    };

    std::cout << "Satellite telemetry example\n"
              << "Sequence: " << sample.sequence << '\n'
              << "Uptime: " << sample.uptimeMs << " ms\n"
              << "Mode: "
              << (sample.mode == satellite::protocol::FlightMode::Safe
                      ? "SAFE"
                      : "STANDBY")
              << '\n'
              << "Bus voltage: " << std::fixed << std::setprecision(2)
              << sample.sensors.busVoltageV << " V\n"
              << "Temperature: " << sample.sensors.temperatureC << " C\n";

    return 0;
}
