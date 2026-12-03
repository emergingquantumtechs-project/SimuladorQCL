cmake_minimum_required(VERSION 3.10)

project(SimuladorQCL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(EnergyScanner
    test/EnergyScanner.cpp
    src/Schrodinger.cpp
    src/Methods.cpp
)

add_executable(EnergySolver
    test/EnergySolver.cpp
    src/Bisection.cpp
    src/Schrodinger.cpp
    src/Methods.cpp
)