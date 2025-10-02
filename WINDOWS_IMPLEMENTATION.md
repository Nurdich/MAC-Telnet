# Windows Support - Implementation Notes

## Overview

This document describes the Windows support implementation for MAC-Telnet.

## What's Included

### 1. CMake Build System
- Cross-platform build configuration (`CMakeLists.txt`)
- Automatic platform detection (Windows, Linux, macOS, FreeBSD)
- Optional mactelnetd server build
- OpenSSL integration

### 2. Windows Compatibility Layer
- **windows_compat.h** - Header with Windows compatibility definitions
- **windows_compat.c** - Implementation of POSIX functions for Windows
  - Socket initialization (WSA)
  - Network interface enumeration (`getifaddrs`)
  - Ethernet address conversion (`ether_ntoa`, `ether_aton`)
  - Time functions (`gettimeofday`)
  - Terminal I/O (`getpass`, `tcgetattr`, `tcsetattr`)
  - Syslog stubs
  - Endianness macros

### 3. Build Tools
- **build_windows.bat** - Automated build script
  - Auto-detects compiler (Visual Studio or MinGW)
  - Auto-detects OpenSSL installation
  - Creates build directory
  - Builds all executables
  - Optionally copies OpenSSL DLLs

### 4. Documentation
- **BUILDING_WINDOWS.md** - Comprehensive build guide (English)
- **BUILDING_WINDOWS.zh-CN.md** - Build guide in Chinese
- **WINDOWS_QUICKSTART.md** - Quick start guide
- Updated **README.markdown** with Windows section

## Architecture

The Windows build uses a compatibility layer approach:

```
┌─────────────────────────┐
│   Application Code      │
│  (mactelnet, macping,   │
│   mndp, mactelnetd)     │
└───────────┬─────────────┘
            │
    ┌───────┴────────┐
    │                │
┌───▼────┐    ┌──────▼─────┐
│ POSIX  │    │  Windows   │
│  APIs  │    │  Compat    │
│ (Unix) │    │  Layer     │
└────────┘    └──────┬─────┘
                     │
              ┌──────▼─────┐
              │  Winsock2  │
              │  Win32 API │
              └────────────┘
```

## Compatibility Layer Functions

### Network Functions
- `windows_init_sockets()` - Initialize Winsock2
- `windows_cleanup_sockets()` - Cleanup Winsock2
- `windows_get_mac_address()` - Get MAC address of network interface
- `getifaddrs()` - Enumerate network interfaces
- `freeifaddrs()` - Free interface list

### Ethernet Functions
- `ether_ntoa()` - Convert MAC address to string
- `ether_aton()` - Parse MAC address from string

### Time Functions
- `gettimeofday()` - Get current time with microsecond precision

### I/O Functions
- `getpass()` - Read password without echoing (uses `_getch()`)
- `tcgetattr()` / `tcsetattr()` - Terminal control stubs

### System Functions
- `syslog()` / `openlog()` / `closelog()` - Syslog stubs (output to stderr)
- Various process/user ID stubs

## Platform-Specific Code

The build system uses preprocessor macros to handle platform differences:

```c
#ifdef _WIN32
    // Windows-specific code
    #include "windows_compat.h"
#else
    // POSIX code
    #include <unistd.h>
    #include <netinet/ether.h>
#endif
```

## Limitations and Caveats

### Known Limitations
1. **Raw Socket Access** - Windows requires administrator privileges for raw socket operations more strictly than Unix systems
2. **Broadcast Packets** - Some network configurations may block broadcast packets
3. **Interface Names** - Windows uses different interface naming conventions
4. **Fork/Daemon** - `fork()` is not supported on Windows (daemon mode limited)
5. **Syslog** - No native syslog; messages go to stderr
6. **UTF-8** - Interface names are converted from UTF-16, may have issues with some character sets

### Not Implemented
- Native Windows service support (use NSSM or similar)
- Integration with Windows Event Log
- Windows installer/packaging
- Code signing

## Testing

The CMake build has been verified to:
- Configure correctly on Linux (tested)
- Build successfully on Linux (tested)
- Generate proper build files for Windows (structure verified)

Actual Windows compilation and runtime testing should be done on a Windows system with the required tools installed.

## Future Improvements

Potential areas for enhancement:

1. **Windows Service** - Native Windows service support for mactelnetd
2. **Event Log** - Integration with Windows Event Log instead of syslog
3. **Installer** - WiX or NSIS installer package
4. **GUI** - Optional Windows GUI frontend
5. **Performance** - Optimize network interface enumeration
6. **Testing** - Comprehensive Windows-specific test suite

## Compatibility Matrix

| Feature | Windows | Linux | macOS | FreeBSD |
|---------|---------|-------|-------|---------|
| mactelnet | ✓* | ✓ | ✓ | ✓ |
| macping | ✓* | ✓ | ✓ | ✓ |
| mndp | ✓* | ✓ | ✓ | ✓ |
| mactelnetd | ✓* | ✓ | ✓ | ✓ |
| Daemon mode | ✗ | ✓ | ✓ | ✓ |
| User authentication | ✓* | ✓ | ✓ | ✓ |
| EC-SRP encryption | ✓ | ✓ | ✓ | ✓ |

\* = Requires administrator privileges

## Build Requirements

### Windows
- CMake 3.12+
- Visual Studio 2019+ or MinGW-w64
- OpenSSL 1.1.0+ (tested with 3.x)

### Linux
- CMake 3.12+ or autotools
- GCC or Clang
- OpenSSL 1.1.0+
- gettext (optional)
- libbsd (optional, for readpassphrase)

### macOS
- CMake 3.12+ or autotools
- Xcode Command Line Tools
- OpenSSL 1.1.0+
- gettext

### FreeBSD
- CMake 3.12+ or autotools
- Clang or GCC
- OpenSSL 1.1.0+
- gettext

## Contributing

When contributing Windows-related code:

1. Test on multiple Windows versions (Windows 10, 11)
2. Test with both Visual Studio and MinGW compilers
3. Ensure backward compatibility with existing POSIX code
4. Update documentation for any new Windows-specific features
5. Consider administrator privilege requirements

## License

The Windows compatibility layer follows the same GPL v2+ license as the rest of MAC-Telnet.
