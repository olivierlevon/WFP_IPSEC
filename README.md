# WFP IPsec Network Communication

A secure Windows network communication project featuring client-server applications with IPsec encryption using Windows Filtering Platform (WFP).

## Overview

This project provides a simple but secure client-server network communication system that leverages Windows IPsec and the Windows Filtering Platform for encryption. The applications support Unicode string communication and are designed for Windows environments.

## Features

- **IPsec Encryption**: Secure communication using Windows IPsec/WFP
- **Dual-Stack Networking**: Full IPv4 and IPv6 support
- **Unicode Support**: Full Unicode string handling
- **Multi-Architecture**: Supports x86 (32-bit), x64 (64-bit), and ARM64
- **Cross-Build System**: Both CMake and Visual Studio project files
- **Simple Protocol**: Easy-to-use string-based communication

## Requirements

### System Requirements
- Windows 10 or later (Windows 11 recommended)
- Administrator privileges (required for IPsec/WFP configuration)

### Build Requirements
- Visual Studio 2019 or later (with C++ desktop development workload)
- CMake 3.15 or later
- Windows SDK 10.0.17763.0 or later

### Supported Architectures
- x86 (32-bit)
- x64 (64-bit)
- ARM64

## Installation

### Quick Install (Windows Installer)

Download and run the latest installer from the [Releases](https://github.com/yourusername/wfp-ipsec/releases) page.

**Two installer formats available:**

#### NSIS Installer (EXE)
```
WFP_IPSEC_Setup_1.0.0.exe
```
- Traditional installer wizard
- Automatic architecture detection
- Component selection (shortcuts, PATH, firewall)
- Smaller file size

#### WiX Installer (MSI)
```
WFP_IPSEC.msi
```
- Windows Installer (MSI) format
- Feature-based installation
- Choose: Client only, Server only, or Both
- Optional source code installation
- Corporate deployment friendly
- Windows Installer logging

**Both installers provide:**
- Start Menu and Desktop shortcuts
- Windows Firewall configuration (optional)
- Documentation and help files
- Complete uninstallation support

### Manual Installation

Build from source using the instructions below.

## Building the Project

### Using CMake

#### For x64:
```bash
build-x64.bat
```

#### For x86:
```bash
build-x86.bat
```

#### For ARM64:
```bash
build-arm64.bat
```

#### Build Installer (NSIS):
```bash
build-installer.bat
```

Requires [NSIS](https://nsis.sourceforge.io/) to be installed. This will create `WFP_IPSEC_Setup_1.0.0.exe`.

#### Build Installer (WiX/MSI):
```bash
build-wix-installer.bat
```

Requires [WiX Toolset](https://wixtoolset.org/) to be installed. This will create `WFP_IPSEC.msi`.

### Using Visual Studio

1. Open `WFP_IPSEC.sln` in Visual Studio
2. Select your desired configuration (Debug/Release) and platform (x86/x64/ARM64)
3. Build the solution (F7 or Build > Build Solution)

### Manual CMake Build

```bash
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

For other architectures, replace `-A x64` with `-A Win32` (x86) or `-A ARM64`.

## Testing

### Quick Test on Localhost

For quick testing, use the provided test scripts:

```bash
# Test with Release build (recommended)
test-localhost.bat

# Test with Debug build (for debugging)
test-localhost-debug.bat

# Test IPv6 connectivity
test-ipv6.bat
```

These scripts will:
1. Automatically start the server in a new window
2. Wait for the server to initialize
3. Start the client in another window
4. Display instructions for testing

**Note:** For full IPsec functionality, right-click the test script and select "Run as administrator".

## Usage

### Running the Server

The server must be started first and requires administrator privileges:

```bash
# Run as Administrator
server.exe [port]
```

Example:
```bash
server.exe 12345
```

If no port is specified, the default port 54321 is used.

### Running the Client

The client can be run with normal user privileges and supports both IPv4 and IPv6:

```bash
client.exe [server_address] [port]
```

Examples:
```bash
# IPv4 (localhost)
client.exe 127.0.0.1 12345

# IPv6 (localhost)
client.exe ::1 12345

# IPv4 (remote)
client.exe 192.168.1.100 12345

# IPv6 (remote)
client.exe 2001:db8::1 12345
```

If no arguments are provided, the client connects to `127.0.0.1:54321` by default.

### Communication

Once connected:
- Type messages in the client and press Enter to send
- The server will receive and display the messages
- The server will echo responses back to the client
- Type `quit` or `exit` to disconnect

## Architecture

### Components

1. **Server Application** (`src/server.c`)
   - Listens for incoming connections
   - Manages IPsec policies via WFP
   - Receives and processes client messages
   - Sends responses back to clients

2. **Client Application** (`src/client.c`)
   - Connects to the server
   - Sends Unicode string messages
   - Receives and displays server responses

3. **Common Utilities** (`src/common.c`, `include/common.h`)
   - Network initialization
   - String handling utilities
   - Error reporting functions

4. **IPsec/WFP Manager** (`src/ipsec_wfp.c`, `include/ipsec_wfp.h`)
   - Windows Filtering Platform integration
   - IPsec policy configuration
   - Security association management

### Network Protocol

The application uses a simple length-prefixed protocol:
- 4 bytes: Message length (little-endian)
- N bytes: UTF-8 encoded message content

### IPsec Configuration

The application configures IPsec policies using:
- **Encryption Algorithm**: AES-256
- **Authentication**: HMAC-SHA256
- **Key Exchange**: IKEv2
- **Mode**: Transport mode (for local/LAN communication)

## Security Considerations

1. **Administrator Privileges**: Required for IPsec/WFP policy configuration
2. **Pre-Shared Keys**: Currently uses hardcoded keys for demonstration purposes
3. **Production Use**: For production environments, implement proper key management
4. **Firewall Rules**: Ensure Windows Firewall allows the application ports

## Documentation

### User Documentation
- [HELP.md](HELP.md) - Detailed usage guide and troubleshooting
- [README.md](README.md) - This file

### API Documentation

The project includes comprehensive Doxygen documentation for the codebase.

#### Generating Documentation

Install [Doxygen](https://www.doxygen.nl/download.html), then run:
```bash
generate-docs.bat
```

Or manually:
```bash
doxygen Doxyfile
```

Documentation will be generated in `docs/html/index.html`

#### Online Documentation
View the latest API documentation at: [Project Documentation](https://yourusername.github.io/wfp-ipsec/)

## Debugging

### Visual Studio Debugger Visualizations

The project includes a `.natvis` file (`winsock.natvis`) that provides enhanced visualizations for network structures in the Visual Studio debugger:

- **sockaddr/sockaddr_in/sockaddr_in6**: Shows readable IP addresses and port numbers
- **in_addr**: Displays IPv4 addresses in dotted notation (e.g., `192.168.1.1`)
- **in6_addr**: Displays IPv6 addresses with automatic compression and special cases (loopback, IPv4-mapped)
- **SOCKET**: Shows handle status (INVALID_SOCKET, valid handle)
- **addrinfo**: Shows address family, socket type, protocol, and addresses in readable format
- **fd_set**: Shows socket count and array
- **timeval**: Shows time in seconds with microsecond precision

The `.natvis` file is automatically loaded when debugging in Visual Studio, making it much easier to inspect network-related variables.

## Troubleshooting

### Common Issues

1. **"Access Denied" errors**
   - Run the server as Administrator
   - Check Windows Firewall settings

2. **Connection timeouts**
   - Verify the server is running
   - Check firewall rules
   - Ensure correct IP address and port

3. **Build errors**
   - Ensure Windows SDK is installed
   - Update Visual Studio to the latest version
   - Check CMake version (3.15+)

See [HELP.md](HELP.md) for more detailed troubleshooting.

## Continuous Integration

This project uses **AppVeyor** for automated builds:

[![Build status](https://ci.appveyor.com/api/projects/status/github/yourusername/wfp-ipsec?svg=true)](https://ci.appveyor.com/project/yourusername/wfp-ipsec)

Every commit automatically builds for:
- x86 (32-bit)
- x64 (64-bit)
- ARM64

Release builds also generate the Windows installer.

## Project Structure

```
WFP_IPSEC/
├── build/              # Build output directory
├── cmake/              # CMake modules
├── docs/               # Documentation
├── include/            # Header files
│   ├── common.h
│   └── ipsec_wfp.h
├── src/                # Source files
│   ├── client.c
│   ├── server.c
│   ├── common.c
│   └── ipsec_wfp.c
├── CMakeLists.txt      # CMake build configuration
├── WFP_IPSEC.sln       # Visual Studio solution
├── server.vcxproj      # Server project file
├── client.vcxproj      # Client project file
├── winsock.natvis      # Visual Studio debugger visualizations
├── build-x64.bat       # x64 build script
├── build-x86.bat       # x86 build script
├── build-arm64.bat     # ARM64 build script
├── build-all.bat       # Build all architectures
├── test-localhost.bat  # Test script (Release build)
├── test-localhost-debug.bat # Test script (Debug build)
├── test-ipv6.bat       # IPv6 connectivity test
├── build-installer.bat # Create NSIS installer
├── build-wix-installer.bat # Create WiX/MSI installer
├── installer.nsi       # NSIS installer script
├── Product.wxs         # WiX installer source
├── license.rtf         # License for installers (RTF format)
├── appveyor.yml        # AppVeyor CI/CD configuration
├── Doxyfile            # Doxygen configuration
├── generate-docs.bat   # Generate API documentation
├── LICENSE             # Apache 2.0 License
├── README.md           # This file
└── HELP.md             # Detailed help
```

## Contributing

Contributions are welcome! Please ensure:
- Code follows the existing style
- All architectures build successfully
- Documentation is updated as needed

## License

This project is licensed under the Apache License 2.0 - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- Windows Filtering Platform documentation
- IPsec implementation guides
- Windows networking community

## Contact

For issues, questions, or contributions, please use the project's issue tracker.
