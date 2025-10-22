cmake_minimum_required(VERSION 3.15)
project(WFP_IPSEC VERSION 1.0.0 LANGUAGES C)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Windows specific settings
if(NOT WIN32)
    message(FATAL_ERROR "This project is designed for Windows only")
endif()

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Multi-architecture support
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(STATUS "Building for x64 (64-bit)")
    set(ARCH_SUFFIX "x64")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(STATUS "Building for x86 (32-bit)")
    set(ARCH_SUFFIX "x86")
else()
    message(STATUS "Building for ARM64")
    set(ARCH_SUFFIX "arm64")
endif()

# Compiler flags
if(MSVC)
    # Enable security features
    add_compile_options(/W4 /WX- /MP)
    add_compile_options(/D_CRT_SECURE_NO_WARNINGS)
    add_compile_options(/DUNICODE /D_UNICODE)

    # Windows version defines
    add_compile_options(/DWINVER=0x0A00)
    add_compile_options(/DNTDDI_VERSION=NTDDI_WIN10_NI)
    add_compile_options(/D_WIN32_WINNT=0x0A00)

    # Architecture-specific optimizations
    if(CMAKE_GENERATOR_PLATFORM STREQUAL "x64" OR CMAKE_GENERATOR_PLATFORM STREQUAL "Win32")
        # x86/x64 optimizations
        add_compile_options(/arch:SSE2)
    elseif(CMAKE_GENERATOR_PLATFORM STREQUAL "ARM64")
        # ARM64 specific flags
        add_compile_options(/D_ARM64_)
    endif()

    # Release optimizations
    set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} /O2 /Ob2 /Oi /Ot /GL")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /LTCG /OPT:REF /OPT:ICF")
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Common library
add_library(common STATIC
    src/common.c
    src/ipsec_wfp.c
)

target_include_directories(common PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# Required Windows libraries
target_link_libraries(common
    ws2_32
    fwpuclnt
    advapi32
)

# Server executable
add_executable(server
    src/server.c
    winsock.natvis
)

target_link_libraries(server
    common
)

# Set output name with architecture suffix
set_target_properties(server PROPERTIES
    OUTPUT_NAME "server_${ARCH_SUFFIX}"
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin/${CMAKE_BUILD_TYPE}
)

# Client executable
add_executable(client
    src/client.c
    winsock.natvis
)

target_link_libraries(client
    common
)

# Set output name with architecture suffix
set_target_properties(client PROPERTIES
    OUTPUT_NAME "client_${ARCH_SUFFIX}"
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin/${CMAKE_BUILD_TYPE}
)

# Installation rules
install(TARGETS server client
    RUNTIME DESTINATION bin
)

install(FILES
    README.md
    LICENSE
    HELP.md
    winsock.natvis
    test-localhost.bat
    test-localhost-debug.bat
    test-ipv6.bat
    DESTINATION .
)

# Print configuration summary
message(STATUS "==========================================")
message(STATUS "WFP_IPSEC Configuration Summary")
message(STATUS "==========================================")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Architecture: ${ARCH_SUFFIX}")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "==========================================")
