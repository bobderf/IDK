cmake_minimum_required(VERSION 3.10)
project(project)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)

# Set constant directorys
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")
set(BIN_DIR "${CMAKE_SOURCE_DIR}/bin")

# Set output directory for binaries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BIN_DIR})

# Automatically collect all C source and header files under src/
file(GLOB_RECURSE PROJECT_SOURCES
    "${SRC_DIR}/*.c"
)
# Obtain all header files for include directories
file(GLOB_RECURSE PROJECT_HEADERS
    "${SRC_DIR}/*.h"
)

# Add executable
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES} ${PROJECT_HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE "${SRC_DIR}")