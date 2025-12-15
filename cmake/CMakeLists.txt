cmake_minimum_required(VERSION 3.16)
project(observer_sim_core CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(observer_sim_harness
  src/SimCoreTypes/src/Stringify.cpp
  src/SimLogging/src/SimLogging.cpp
  src/SimLogging/src/ManifestWriter.cpp
  src/SimEnforcement/src/EnforcementRegistry.cpp
  src/SimEyes/src/SimEyes.cpp
  src/Harness/src/LocalHarness.cpp
  src/Harness/src/main.cpp
)

target_include_directories(observer_sim_harness PRIVATE
  src/SimCoreTypes/include
  src/SimLogging/include
  src/SimEnforcement/include
  src/SimEyes/include
  src/Harness/include
)

if (MSVC)
  target_compile_options(observer_sim_harness PRIVATE /W4)
else()
  target_compile_options(observer_sim_harness PRIVATE -Wall -Wextra -Wpedantic)
endif()
