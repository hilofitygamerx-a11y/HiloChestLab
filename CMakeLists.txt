cmake_minimum_required(VERSION 3.29)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
project(HiloChestLab VERSION 0.5.4 LANGUAGES CXX)

if (NOT DEFINED ENV{GEODE_SDK} OR NOT EXISTS "$ENV{GEODE_SDK}/CMakeLists.txt")
    message(FATAL_ERROR
        "A valid GEODE_SDK was not found. Install the official Geode SDK and verify GEODE_SDK."
    )
endif()

message(STATUS "Using Geode SDK: $ENV{GEODE_SDK}")
file(GLOB_RECURSE HILOCHESTLAB_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
add_library(${PROJECT_NAME} SHARED ${HILOCHESTLAB_SOURCES})
add_subdirectory("$ENV{GEODE_SDK}" "${CMAKE_CURRENT_BINARY_DIR}/geode")
setup_geode_mod(${PROJECT_NAME})
