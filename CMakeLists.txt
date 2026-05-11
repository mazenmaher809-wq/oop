cmake_minimum_required(VERSION 3.12)
project(EmergencyCaseManagement)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Od /Zi")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/gui/include)

# Source files
set(SOURCES
    src/validated_gui.cpp
    src/Patient.cpp
    src/HardwareDevice.cpp
    src/AISymptomAnalyzer.cpp
    src/DatabaseManager.cpp
    src/EmergencySorter.cpp
)

# Header files
set(HEADERS
    include/Patient.h
    include/HardwareDevice.h
    include/AISymptomAnalyzer.h
    include/DatabaseManager.h
    include/EmergencySorter.h
)

# Create executable
add_executable(emergency_system WIN32 ${SOURCES} ${HEADERS})

# For Windows compatibility with filesystem
if(MSVC)
    target_compile_definitions(emergency_system PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# Link Qt libraries for GUI application
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
target_link_libraries(emergency_system PRIVATE Qt6::Core Qt6::Widgets)

# Set output directory
set_target_properties(emergency_system PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin
)

# Create build directories
file(MAKE_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
file(MAKE_DIRECTORY ${PROJECT_BINARY_DIR}/database)

# Copy database directory to build directory
file(COPY ${PROJECT_SOURCE_DIR}/database DESTINATION ${PROJECT_BINARY_DIR})

# Installation
install(TARGETS emergency_system
    RUNTIME DESTINATION bin
)

# Custom target to run the application
add_custom_target(run
    COMMAND emergency_system
    DEPENDS emergency_system
    WORKING_DIRECTORY ${PROJECT_BINARY_DIR}/bin
    COMMENT "Running Emergency Management System"
)

# Print configuration information
message(STATUS "Emergency Case Management System Configuration:")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Source Directory: ${PROJECT_SOURCE_DIR}")
message(STATUS "  Binary Directory: ${PROJECT_BINARY_DIR}")
