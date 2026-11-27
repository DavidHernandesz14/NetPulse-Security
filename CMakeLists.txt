
cmake_minimum_required(VERSION 3.16)

project(NetPulseSecurity VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find the SQLite library.
find_package(SQLite3 REQUIRED)

# Main application components.
add_library(netpulse_core
    src/simulator.cpp
    src/detector.cpp
    src/monitor.cpp
    src/database.cpp
)

target_include_directories(netpulse_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(netpulse_core
    PUBLIC
        SQLite::SQLite3
)

# NetPulse executable.
add_executable(netpulse
    src/main.cpp
)

target_link_libraries(netpulse
    PRIVATE netpulse_core
)

# Enable automated testing.
enable_testing()

# Detection algorithm tests.
add_executable(test_detector
    tests/test_detector.cpp
)

target_link_libraries(test_detector
    PRIVATE netpulse_core
)

add_test(
    NAME DetectorTests
    COMMAND test_detector
)

# SQLite database tests.
add_executable(test_database
    tests/test_database.cpp
)

target_link_libraries(test_database
    PRIVATE netpulse_core
)

add_test(
    NAME DatabaseTests
    COMMAND test_database
)
