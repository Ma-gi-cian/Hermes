cmake_minimum_required(VERSION 3.13)
project(NeutronEngine)

# 1. Standard C++17 is required for Hermes and JSI
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 2. Path Definitions (Adjust these to your local paths)
set(HERMES_SRC_DIR "/home/jha/workspace/projects/hermes")
set(HERMES_BUILD_DIR "${HERMES_SRC_DIR}/build")

# 3. Define Include Directories
# This mimics the React Native 'ReactCommon' header search paths
include_directories(
    ${HERMES_SRC_DIR}/API
    ${HERMES_SRC_DIR}/API/jsi

    # Core JSI Headers (found inside Hermes source)
    ${HERMES_SRC_DIR}/public/jsi
    
    # Public Hermes API
    ${HERMES_SRC_DIR}/public
    ${HERMES_SRC_DIR}/include
    
    # Generated headers (config.h, etc.) from your build folder
    ${HERMES_BUILD_DIR}/include
    
    # LLVH (Internal dependency for Hermes types)
    ${HERMES_SRC_DIR}/external/llvh/include
    ${HERMES_BUILD_DIR}/external/llvh/include
)

# 4. Mandatory Compiler Flags
# Hermes and JSI are built with -fno-rtti. 
# If your app uses RTTI, it will crash or fail to link.
add_compile_options(-fno-rtti)

# Define this to match the Bridgeless integration you were looking at
add_definitions(-DHERMES_ENABLE_DEBUGGER=1)

# 5. The Executable
add_executable(neutron_app main.cpp)

# 6. Linking
# We link the .so and the system dependencies required by Hermes
target_link_libraries(neutron_app
    ${HERMES_BUILD_DIR}/lib/libhermesvm.so
    dl
    pthread
)