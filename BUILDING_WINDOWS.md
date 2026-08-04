# Building MAC-Telnet on Windows

This guide explains how to build MAC-Telnet on Windows using CMake and different compilers.

## Prerequisites

### Required Software

1. **CMake** (version 3.12 or later)
   - Download from: https://cmake.org/download/
   - Add CMake to your system PATH during installation

2. **OpenSSL for Windows**
   - Download from: https://slproweb.com/products/Win32OpenSSL.html
   - Install the full version (not the light version)
   - Default installation path: `C:\Program Files\OpenSSL-Win64`

3. **A C Compiler** - Choose one:
   - **Visual Studio 2019 or later** (Recommended)
     - Download Visual Studio Community: https://visualstudio.microsoft.com/
     - During installation, select "Desktop development with C++"
   
   - **MinGW-w64**
     - Download from: https://www.mingw-w64.org/
     - Or use MSYS2: https://www.msys2.org/
     - Install gcc: `pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake`

## Building with Visual Studio

### Using Command Line

1. Open "x64 Native Tools Command Prompt for VS 2019" (or your VS version)

2. Navigate to the MAC-Telnet source directory:
   ```cmd
   cd C:\path\to\MAC-Telnet
   ```

3. Create a build directory:
   ```cmd
   mkdir build
   cd build
   ```

4. Configure the project with CMake:
   ```cmd
   cmake .. -G "Visual Studio 16 2019" -A x64 ^
     -DOPENSSL_ROOT_DIR="C:\Program Files\OpenSSL-Win64" ^
     -DBUILD_MACTELNETD=ON
   ```
   
   Note: Adjust the Visual Studio version and OpenSSL path as needed.

5. Build the project:
   ```cmd
   cmake --build . --config Release
   ```

6. The executables will be in `build\Release\`:
   - `mactelnet.exe`
   - `macping.exe`
   - `mndp.exe`
   - `mactelnetd.exe` (if enabled)

### Using Visual Studio IDE

1. Open Visual Studio

2. Select "Open a local folder" and choose the MAC-Telnet source directory

3. Visual Studio should automatically detect CMakeLists.txt

4. Configure CMake settings:
   - Go to Project → CMake Settings
   - Add OpenSSL path to CMake command arguments:
     ```
     -DOPENSSL_ROOT_DIR="C:\Program Files\OpenSSL-Win64"
     ```

5. Build → Build All

## Building with MinGW-w64

### Using MSYS2

1. Install MSYS2 from https://www.msys2.org/

2. Open MSYS2 MinGW 64-bit terminal

3. Install required packages:
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-openssl make
   ```

4. Navigate to MAC-Telnet directory:
   ```bash
   cd /c/path/to/MAC-Telnet
   ```

5. Create and enter build directory:
   ```bash
   mkdir build && cd build
   ```

6. Configure and build:
   ```bash
   cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
   mingw32-make
   ```

7. Executables will be in `build/`:
   - `mactelnet.exe`
   - `macping.exe`
   - `mndp.exe`
   - `mactelnetd.exe`

## Using the Build Script

For convenience, you can use the provided `build_windows.bat` script:

```cmd
build_windows.bat
```

This script will:
- Detect your compiler (Visual Studio or MinGW)
- Set up OpenSSL paths
- Create a build directory
- Configure and build the project
- Copy the executables to a `bin` directory

## Build Options

You can customize the build with these CMake options:

- `BUILD_MACTELNETD=ON/OFF` - Build the server component (default: ON)
- `CMAKE_BUILD_TYPE=Release/Debug` - Build type (default: Release)
- `OPENSSL_ROOT_DIR=<path>` - Path to OpenSSL installation

Example:
```cmd
cmake .. -DBUILD_MACTELNETD=OFF -DCMAKE_BUILD_TYPE=Debug
```

## Troubleshooting

### OpenSSL Not Found

If CMake cannot find OpenSSL:

1. Make sure OpenSSL is installed
2. Set the `OPENSSL_ROOT_DIR` environment variable:
   ```cmd
   set OPENSSL_ROOT_DIR=C:\Program Files\OpenSSL-Win64
   ```
3. Or specify it in the CMake command:
   ```cmd
   cmake .. -DOPENSSL_ROOT_DIR="C:\Program Files\OpenSSL-Win64"
   ```

### Missing DLLs at Runtime

If you get DLL errors when running the executables:

1. Add OpenSSL bin directory to PATH:
   ```cmd
   set PATH=%PATH%;C:\Program Files\OpenSSL-Win64\bin
   ```

2. Or copy the required DLLs to the same directory as the executables:
   - `libcrypto-3-x64.dll` (or `libcrypto-1_1-x64.dll` for OpenSSL 1.1)
   - `libssl-3-x64.dll` (or `libssl-1_1-x64.dll` for OpenSSL 1.1)

### Windows Firewall

On Windows, you may need to allow the programs through the firewall:
1. Run the executables as Administrator the first time
2. Or manually add firewall rules for the programs

## Running the Programs

After building, you can run the programs from the command prompt:

```cmd
# Discover MikroTik devices
mndp.exe

# List available devices
mactelnet.exe -l

# Connect to a device
mactelnet.exe <MAC-address>

# Ping a device
macping.exe <MAC-address>
```

## Notes

- **Administrator privileges**: Some operations (especially raw socket access) may require running as Administrator on Windows
- **Network drivers**: The Windows version uses standard Winsock2 APIs, which should work with most network adapters
- **Limitations**: Some features available on Linux/macOS may have limited functionality on Windows due to platform differences

## Getting Help

If you encounter issues:

1. Check that all prerequisites are installed correctly
2. Verify OpenSSL installation and paths
3. Try running CMake with verbose output: `cmake .. --debug-output`
4. Report issues on GitHub: https://github.com/haakonnessjoen/MAC-Telnet/issues
