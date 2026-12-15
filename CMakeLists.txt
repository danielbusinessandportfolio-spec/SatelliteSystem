cmake_minimum_required(VERSION 3.20)

project(SatelliteSystem VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(satellite_core
    firmware/flight-computer/src/flight_computer.cpp
)
target_include_directories(satellite_core
    PUBLIC
        firmware/flight-computer/include
        protocol/include
)

add_executable(satellite_simulator
    simulator/src/main.cpp
)
target_link_libraries(satellite_simulator PRIVATE satellite_core)

add_executable(ground_console
    ground/src/main.cpp
)
target_include_directories(ground_console PRIVATE protocol/include)

if(WIN32)
    add_executable(satellite_dashboard WIN32
        ground/src/window_main.cpp
    )
    target_link_libraries(satellite_dashboard PRIVATE satellite_core)
endif()