#include "satellite/flight_computer.hpp"

#include <iomanip>
#include <iostream>

int main() {
    satellite::FlightComputer flightComputer;
    flightComputer.setMode(satellite::protocol::FlightMode::Standby);

    constexpr std::uint32_t tickMs = 1000;

    for (int tick = 0; tick < 5; ++tick) {
        const float voltage = 7.4F - (0.01F * static_cast<float>(tick));
        const float temperature = 21.0F + (0.5F * static_cast<float>(tick));

        flightComputer.update(
            tickMs,
            satellite::protocol::SensorSnapshot{voltage, temperature}
        );

        const auto& frame = flightComputer.telemetry();
        std::cout << "TM seq=" << frame.sequence
                  << " uptime_ms=" << frame.uptimeMs
                  << " voltage_v=" << std::fixed << std::setprecision(2)
                  << frame.sensors.busVoltageV
                  << " temperature_c=" << frame.sensors.temperatureC
                  << '\n';
    }

    return 0;
}
