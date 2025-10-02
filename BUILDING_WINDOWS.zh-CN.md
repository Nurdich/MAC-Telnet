# MAC-Telnet Windows 编译指南

本指南说明如何在 Windows 系统上使用 CMake 和不同的编译器编译 MAC-Telnet。

## 必备软件

### 必需安装

1. **CMake** (版本 3.12 或更高)
   - 下载地址: https://cmake.org/download/
   - 安装时选择添加 CMake 到系统 PATH

2. **Windows 版 OpenSSL**
   - 下载地址: https://slproweb.com/products/Win32OpenSSL.html
   - 安装完整版（不是 Light 版本）
   - 默认安装路径: `C:\Program Files\OpenSSL-Win64`

3. **C 编译器** - 选择其中之一:
   - **Visual Studio 2019 或更高版本** (推荐)
     - 下载 Visual Studio Community: https://visualstudio.microsoft.com/
     - 安装时选择"使用 C++ 的桌面开发"工作负载
   
   - **MinGW-w64**
     - 下载地址: https://www.mingw-w64.org/
     - 或使用 MSYS2: https://www.msys2.org/
     - 安装 gcc: `pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake`

## 使用 Visual Studio 编译

### 命令行方式

1. 打开 "x64 Native Tools Command Prompt for VS 2019"（或您的 VS 版本）

2. 切换到 MAC-Telnet 源代码目录:
   ```cmd
   cd C:\path\to\MAC-Telnet
   ```

3. 创建构建目录:
   ```cmd
   mkdir build
   cd build
   ```

4. 使用 CMake 配置项目:
   ```cmd
   cmake .. -G "Visual Studio 16 2019" -A x64 ^
     -DOPENSSL_ROOT_DIR="C:\Program Files\OpenSSL-Win64" ^
     -DBUILD_MACTELNETD=ON
   ```
   
   注意：根据需要调整 Visual Studio 版本和 OpenSSL 路径。

5. 编译项目:
   ```cmd
   cmake --build . --config Release
   ```

6. 可执行文件将位于 `build\Release\` 目录:
   - `mactelnet.exe`
   - `macping.exe`
   - `mndp.exe`
   - `mactelnetd.exe` (如果启用)

### 使用 Visual Studio IDE

1. 打开 Visual Studio

2. 选择"打开本地文件夹"并选择 MAC-Telnet 源代码目录

3. Visual Studio 应该会自动检测到 CMakeLists.txt

4. 配置 CMake 设置:
   - 转到 项目 → CMake 设置
   - 在 CMake 命令参数中添加 OpenSSL 路径:
     ```
     -DOPENSSL_ROOT_DIR="C:\Program Files\OpenSSL-Win64"
     ```

5. 生成 → 全部生成

## 使用 MinGW-w64 编译

### 使用 MSYS2

1. 从 https://www.msys2.org/ 安装 MSYS2

2. 打开 MSYS2 MinGW 64-bit 终端

3. 安装所需包:
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-openssl make
   ```

4. 切换到 MAC-Telnet 目录:
   ```bash
   cd /c/path/to/MAC-Telnet
   ```

5. 创建并进入构建目录:
   ```bash
   mkdir build && cd build
   ```

6. 配置和编译:
   ```bash
   cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
   mingw32-make
   ```

7. 可执行文件将位于 `build/` 目录:
   - `mactelnet.exe`
   - `macping.exe`
   - `mndp.exe`
   - `mactelnetd.exe`

## 使用编译脚本

为方便起见，您可以使用提供的 `build_windows.bat` 脚本:

```cmd
build_windows.bat
```

此脚本将:
- 自动检测您的编译器（Visual Studio 或 MinGW）
- 设置 OpenSSL 路径
- 创建构建目录
- 配置并编译项目
- 将可执行文件复制到 `bin` 目录

## 编译选项

您可以使用这些 CMake 选项自定义编译:

- `BUILD_MACTELNETD=ON/OFF` - 编译服务器组件（默认: ON）
- `CMAKE_BUILD_TYPE=Release/Debug` - 编译类型（默认: Release）
- `OPENSSL_ROOT_DIR=<路径>` - OpenSSL 安装路径

示例:
```cmd
cmake .. -DBUILD_MACTELNETD=OFF -DCMAKE_BUILD_TYPE=Debug
```

## 故障排除

### 找不到 OpenSSL

如果 CMake 无法找到 OpenSSL:

1. 确保 OpenSSL 已安装
2. 设置 `OPENSSL_ROOT_DIR` 环境变量:
   ```cmd
   set OPENSSL_ROOT_DIR=C:\Program Files\OpenSSL-Win64
   ```
3. 或在 CMake 命令中指定:
   ```cmd
   cmake .. -DOPENSSL_ROOT_DIR="C:\Program Files\OpenSSL-Win64"
   ```

### 运行时缺少 DLL

如果运行可执行文件时出现 DLL 错误:

1. 将 OpenSSL bin 目录添加到 PATH:
   ```cmd
   set PATH=%PATH%;C:\Program Files\OpenSSL-Win64\bin
   ```

2. 或将所需的 DLL 复制到可执行文件所在目录:
   - `libcrypto-3-x64.dll` (或 OpenSSL 1.1 的 `libcrypto-1_1-x64.dll`)
   - `libssl-3-x64.dll` (或 OpenSSL 1.1 的 `libssl-1_1-x64.dll`)

### Windows 防火墙

在 Windows 上，您可能需要允许程序通过防火墙:
1. 首次以管理员身份运行可执行文件
2. 或手动为程序添加防火墙规则

## 运行程序

编译后，您可以从命令提示符运行程序:

```cmd
# 发现 MikroTik 设备
mndp.exe

# 列出可用设备
mactelnet.exe -l

# 连接到设备
mactelnet.exe <MAC地址>

# Ping 设备
macping.exe <MAC地址>
```

## 注意事项

- **管理员权限**: 某些操作（特别是原始套接字访问）可能需要在 Windows 上以管理员身份运行
- **网络驱动程序**: Windows 版本使用标准 Winsock2 API，应该与大多数网络适配器兼容
- **功能限制**: 由于平台差异，Linux/macOS 上可用的某些功能在 Windows 上可能功能有限

## 获取帮助

如果遇到问题:

1. 检查所有必备软件是否正确安装
2. 验证 OpenSSL 安装和路径
3. 尝试使用详细输出运行 CMake: `cmake .. --debug-output`
4. 在 GitHub 上报告问题: https://github.com/haakonnessjoen/MAC-Telnet/issues
