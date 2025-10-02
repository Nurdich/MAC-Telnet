# Quick Start Guide for Windows Users

## Prerequisites

Before building MAC-Telnet on Windows, you need:

1. **CMake** - [Download here](https://cmake.org/download/)
2. **OpenSSL** - [Download here](https://slproweb.com/products/Win32OpenSSL.html)
3. **Visual Studio 2019+** or **MinGW-w64**

## Build Steps

### Option 1: Automated Build (Recommended)

1. Open Command Prompt (cmd.exe)
2. Navigate to the MAC-Telnet directory
3. Run: `build_windows.bat`
4. Executables will be in the `bin` directory

### Option 2: Manual Build with Visual Studio

```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64 -DOPENSSL_ROOT_DIR="C:\Program Files\OpenSSL-Win64"
cmake --build . --config Release
```

Executables will be in `build\Release\`

### Option 3: Manual Build with MinGW (via MSYS2)

```bash
# Install dependencies first
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-openssl make

# Build
mkdir build && cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
mingw32-make
```

Executables will be in `build/`

## Running the Programs

After building, you can use the programs from Command Prompt:

```cmd
# Discover MikroTik devices on your network
mndp.exe

# List available devices
mactelnet.exe -l

# Connect to a device by MAC address
mactelnet.exe 00:0C:42:43:58:A5

# Ping a device
macping.exe 00:0C:42:43:58:A5
```

## Common Issues

### "Cannot find OpenSSL"
- Make sure OpenSSL is installed
- Set environment variable: `set OPENSSL_ROOT_DIR=C:\Program Files\OpenSSL-Win64`

### "Missing DLL when running"
- Copy OpenSSL DLLs from `C:\Program Files\OpenSSL-Win64\bin\` to your executable directory
- Or add OpenSSL bin directory to your PATH

### "Access denied" or "Operation not permitted"
- Run Command Prompt as Administrator
- Add firewall exception for the programs

## Need More Help?

See detailed documentation:
- English: [BUILDING_WINDOWS.md](BUILDING_WINDOWS.md)
- 中文: [BUILDING_WINDOWS.zh-CN.md](BUILDING_WINDOWS.zh-CN.md)

Or report issues at: https://github.com/haakonnessjoen/MAC-Telnet/issues
