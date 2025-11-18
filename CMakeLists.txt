cmake_minimum_required(VERSION 3.16)

project(SharedMemory
        VERSION 0.1.0
        DESCRIPTION "High-performance lock-free shared_memory"
        LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Platform detection
if(APPLE)
    message(STATUS "Building for macOS")
elseif(UNIX AND NOT APPLE)
    message(STATUS "Building for Linux")
elseif(WIN32)
    message(STATUS "Building for Windows")
endif()

# Cross-platform Qt path detection
# Try to find Qt automatically, but allow override via CMAKE_PREFIX_PATH
if(NOT DEFINED CMAKE_PREFIX_PATH)
    if(APPLE)
        # macOS - Check both Homebrew locations (Apple Silicon and Intel)
        if(EXISTS "/opt/homebrew/opt/qt@6")
            set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt@6")
        elseif(EXISTS "/opt/homebrew/opt/qt")
            set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt")
        elseif(EXISTS "/usr/local/opt/qt@6")
            set(CMAKE_PREFIX_PATH "/usr/local/opt/qt@6")
        elseif(EXISTS "/usr/local/opt/qt")
            set(CMAKE_PREFIX_PATH "/usr/local/opt/qt")
        endif()
    elseif(WIN32)
        # Windows - Common Qt installation paths
        file(GLOB QT_PATHS "C:/Qt/6.*/msvc*" "C:/Qt/6.*/mingw*")
        if(QT_PATHS)
            list(GET QT_PATHS 0 QT_PATH)
            set(CMAKE_PREFIX_PATH "${QT_PATH}")
        endif()
    endif()
    # Linux typically has Qt in system paths, so no need to set CMAKE_PREFIX_PATH
endif()

# Enable Qt's automatic processing of moc, uic, rcc as needed
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find required Qt packages (Core is needed for QSharedMemory)
find_package(Qt6 COMPONENTS Core QUIET)

# Fallback to Qt5 if Qt6 is not found
if(NOT Qt6_FOUND)
    message(STATUS "Qt6 not found, trying Qt5...")
    find_package(Qt5 COMPONENTS Core REQUIRED)
    set(QT_VERSION_MAJOR 5)
else()
    set(QT_VERSION_MAJOR 6)
endif()

message(STATUS "Using Qt${QT_VERSION_MAJOR}")

# Compiler-specific flags
if(MSVC)
    # Visual Studio specific flags
    add_compile_options(/W4 /WX- /permissive-)
    # Enable UTF-8 encoding
    add_compile_options(/utf-8)
else()
    # GCC and Clang flags
    add_compile_options(-Wall -Wextra -pedantic)
    # Position Independent Code for shared libraries
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# Platform-specific definitions
if(WIN32)
    add_compile_definitions(
        UNICODE
        _UNICODE
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
endif()

# Create executable for producer
add_executable(producer producer.cpp)

# Link Qt Core to producer (support both Qt5 and Qt6)
if(QT_VERSION_MAJOR EQUAL 6)
    target_link_libraries(producer Qt6::Core)
else()
    target_link_libraries(producer Qt5::Core)
endif()

# Platform-specific linking for producer
if(UNIX AND NOT APPLE)
    target_link_libraries(producer pthread rt)
endif()

# Create executable for consumer
add_executable(consumer consumer.cpp)

# Link Qt Core to consumer (support both Qt5 and Qt6)
if(QT_VERSION_MAJOR EQUAL 6)
    target_link_libraries(consumer Qt6::Core)
else()
    target_link_libraries(consumer Qt5::Core)
endif()

# Platform-specific linking for consumer
if(UNIX AND NOT APPLE)
    target_link_libraries(consumer pthread rt)
endif()

# Installation rules
install(TARGETS producer consumer
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
)

# Print configuration summary
message(STATUS "========================================")
message(STATUS "Configuration Summary:")
message(STATUS "  CMake Version: ${CMAKE_VERSION}")
message(STATUS "  System: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Processor: ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Qt Version: ${QT_VERSION_MAJOR}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
if(CMAKE_PREFIX_PATH)
    message(STATUS "  Qt Path: ${CMAKE_PREFIX_PATH}")
endif()
message(STATUS "========================================")

# Set default build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build (Debug or Release)" FORCE)
endif()
