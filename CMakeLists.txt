cmake_minimum_required(VERSION 3.12)
project(mactelnet VERSION 0.6.3 LANGUAGES C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Options
option(BUILD_MACTELNETD "Build mactelnetd server" ON)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

# Platform detection
if(WIN32)
    set(WINDOWS TRUE)
    add_definitions(-D_WIN32_WINNT=0x0600)  # Windows Vista or later
    add_definitions(-DWIN32_LEAN_AND_MEAN)
elseif(APPLE)
    set(MACOS TRUE)
elseif(UNIX)
    set(LINUX TRUE)
endif()

# Find required packages
if(NOT WINDOWS)
    find_package(Gettext)
    if(NOT GETTEXT_FOUND)
        message(WARNING "Gettext not found - internationalization will be disabled")
    endif()
endif()

find_package(OpenSSL REQUIRED)
if(OPENSSL_FOUND)
    include_directories(${OPENSSL_INCLUDE_DIR})
endif()

# Platform-specific configurations
if(WINDOWS)
    # Windows specific libraries
    set(PLATFORM_LIBS ws2_32 iphlpapi)
    
    # Disable some warnings on Windows
    if(MSVC)
        add_definitions(-D_CRT_SECURE_NO_WARNINGS)
        add_definitions(-D_WINSOCK_DEPRECATED_NO_WARNINGS)
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /W3")
    else()
        # MinGW
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall")
    endif()
elseif(MACOS)
    # macOS specific
    find_library(COREFOUNDATION_LIBRARY CoreFoundation)
    find_library(SYSTEMCONFIGURATION_LIBRARY SystemConfiguration)
    set(PLATFORM_LIBS ${COREFOUNDATION_LIBRARY} ${SYSTEMCONFIGURATION_LIBRARY} pthread)
elseif(LINUX)
    # Linux specific
    set(PLATFORM_LIBS pthread rt)
    
    # Check for libbsd
    find_library(LIBBSD bsd)
    if(LIBBSD)
        list(APPEND PLATFORM_LIBS ${LIBBSD})
    endif()
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)
include_directories(${CMAKE_CURRENT_BINARY_DIR}/src)

# Generate config.h
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/config.h.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/src/config.h
)

# Source files
set(COMMON_SOURCES
    src/protocol.c
    src/protocol.h
    src/extra.h
    src/utlist.h
)

set(INTERFACE_SOURCES
    src/interfaces.c
    src/interfaces.h
)

set(MACTELNET_SOURCES
    src/mactelnet.c
    src/mactelnet.h
    src/console.c
    src/console.h
    src/mndp.c
    src/mndp.h
    src/autologin.c
    src/autologin.h
    src/mtwei.c
    src/mtwei.h
    ${COMMON_SOURCES}
    ${INTERFACE_SOURCES}
)

set(MACTELNETD_SOURCES
    src/mactelnetd.c
    src/console.c
    src/console.h
    src/users.c
    src/users.h
    src/mtwei.c
    src/mtwei.h
    ${COMMON_SOURCES}
    ${INTERFACE_SOURCES}
)

set(MACPING_SOURCES
    src/macping.c
    ${COMMON_SOURCES}
    ${INTERFACE_SOURCES}
)

set(MNDP_SOURCES
    src/mndp.c
    src/mndp.h
    ${COMMON_SOURCES}
)

# Add Windows compatibility layer if needed
if(WINDOWS)
    list(APPEND MACTELNET_SOURCES src/windows_compat.c src/windows_compat.h)
    list(APPEND MACTELNETD_SOURCES src/windows_compat.c src/windows_compat.h)
    list(APPEND MACPING_SOURCES src/windows_compat.c src/windows_compat.h)
    list(APPEND MNDP_SOURCES src/windows_compat.c src/windows_compat.h)
endif()

# Build executables
add_executable(mactelnet ${MACTELNET_SOURCES})
target_compile_definitions(mactelnet PRIVATE FROM_MACTELNET)
target_link_libraries(mactelnet ${OPENSSL_LIBRARIES} ${PLATFORM_LIBS})

add_executable(macping ${MACPING_SOURCES})
target_link_libraries(macping ${PLATFORM_LIBS})

add_executable(mndp ${MNDP_SOURCES})
target_link_libraries(mndp ${PLATFORM_LIBS})

if(BUILD_MACTELNETD)
    add_executable(mactelnetd ${MACTELNETD_SOURCES})
    target_compile_definitions(mactelnetd PRIVATE FROM_MACTELNETD)
    if(NOT WINDOWS)
        target_compile_definitions(mactelnetd PRIVATE USERSFILE="${CMAKE_INSTALL_PREFIX}/etc/mactelnetd.users")
    else()
        target_compile_definitions(mactelnetd PRIVATE USERSFILE="mactelnetd.users")
    endif()
    target_link_libraries(mactelnetd ${OPENSSL_LIBRARIES} ${PLATFORM_LIBS})
endif()

# Installation
if(NOT WINDOWS)
    install(TARGETS mactelnet macping mndp DESTINATION bin)
    if(BUILD_MACTELNETD)
        install(TARGETS mactelnetd DESTINATION sbin)
    endif()
else()
    install(TARGETS mactelnet macping mndp DESTINATION .)
    if(BUILD_MACTELNETD)
        install(TARGETS mactelnetd DESTINATION .)
    endif()
endif()

# Documentation (skip on Windows for now)
if(NOT WINDOWS)
    add_subdirectory(doc)
endif()
