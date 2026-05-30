cmake_minimum_required(VERSION 3.16)
project(project)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)

# Set constant directories
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")

# Set the output directory for built objects per-configuration (Debug/Release)
# so dynamic libraries are placed under the build folder automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# Automatically collect all C source and header files under src/
file(GLOB_RECURSE PROJECT_SOURCES
    "${SRC_DIR}/*.c"
)
# Obtain all header files for include directories
file(GLOB_RECURSE PROJECT_HEADERS
    "${SRC_DIR}/*.h"
)

# Add executable
add_executable(${PROJECT_NAME} WIN32 ${PROJECT_SOURCES} ${PROJECT_HEADERS})

# Include the  header files
target_include_directories(${PROJECT_NAME} PRIVATE "${SRC_DIR}")

# Link to the actual SDL3 library.
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3_test SDL3::SDL3)