# WFP IPsec - Detailed Help Guide

This document provides detailed information about building, configuring, and using the WFP IPsec network communication system.

## Table of Contents

1. [System Requirements](#system-requirements)
2. [Installation](#installation)
3. [Building the Project](#building-the-project)
4. [Configuration](#configuration)
5. [Running the Applications](#running-the-applications)
6. [IPsec and WFP Details](#ipsec-and-wfp-details)
7. [Troubleshooting](#troubleshooting)
8. [Advanced Usage](#advanced-usage)
9. [Security Considerations](#security-considerations)
10. [FAQ](#faq)

## System Requirements

### Operating System
- Windows 10 (version 1809 or later)
- Windows 11 (recommended)
- Windows Server 2019 or later

### Development Tools
- **Visual Studio 2019 or later** with:
  - C++ Desktop Development workload
  - Windows 10/11 SDK (10.0.17763.0 or later)
  - Optional: ARM64 build tools (for ARM64 builds)
- **CMake 3.15 or later**
- **Git** (optional, for version control)

### Runtime Requirements
- Windows Filtering Platform (built into Windows)
- Administrator privileges (for server with IPsec)
- Network connectivity

## Installation

### Option 1: Using the Windows Installer (Recommended)

Two installer formats are available:

#### NSIS Installer (EXE) - Traditional

1. **Download** `WFP_IPSEC_Setup_1.0.0.exe` from [Releases](https://github.com/yourusername/wfp-ipsec/releases)

2. **Run the installer** (requires Administrator privileges):
   - Right-click the installer and select "Run as Administrator"
   - Follow the installation wizard

3. **Select components**:
   - Core Files (required) - Server and client executables
   - Start Menu Shortcuts (recommended)
   - Desktop Shortcuts (optional)
   - Add to PATH (optional) - Allows running from any directory
   - Windows Firewall Rules (recommended) - Automatically configures firewall
   - Source Code (optional) - For developers

4. **Complete installation**:
   - The installer will detect your system architecture (x86/x64/ARM64)
   - Install appropriate binaries automatically
   - Configure Windows Firewall if selected
   - Create shortcuts if selected

5. **Launch**:
   - From Start Menu: "WFP IPsec > Server (Run as Admin)"
   - From Desktop: "WFP IPsec Server" shortcut
   - From Command Prompt: `server.exe` (if added to PATH)

#### WiX Installer (MSI) - Enterprise/Corporate

1. **Download** `WFP_IPSEC.msi` from [Releases](https://github.com/yourusername/wfp-ipsec/releases)

2. **Install** (multiple methods):
   - **GUI**: Double-click `WFP_IPSEC.msi`
   - **Silent**: `msiexec /i WFP_IPSEC.msi /quiet`
   - **With logging**: `msiexec /i WFP_IPSEC.msi /L*v install.log`

3. **Feature Selection** (during GUI installation):
   - **Server Application**: IPsec server (requires admin to run)
   - **Client Application**: IPsec client
   - **Documentation**: Help files and license (always installed)
   - **Source Code**: Full source code and build scripts (optional)
   - **Firewall Configuration**: Automatic firewall rules (optional)

4. **Advanced Installation Options**:
   ```cmd
   # Install only client
   msiexec /i WFP_IPSEC.msi ADDLOCAL=ClientFeature,DocumentationFeature /quiet

   # Install only server
   msiexec /i WFP_IPSEC.msi ADDLOCAL=ServerFeature,DocumentationFeature /quiet

   # Install everything including source
   msiexec /i WFP_IPSEC.msi ADDLOCAL=ALL /quiet

   # Custom install directory
   msiexec /i WFP_IPSEC.msi INSTALLFOLDER="C:\CustomPath\WFP_IPSEC" /quiet

   # Uninstall
   msiexec /x WFP_IPSEC.msi /quiet
   ```

5. **Group Policy Deployment**:
   - The MSI can be deployed via Group Policy
   - Use ADDLOCAL parameter for feature selection
   - Enable logging for deployment tracking

**Comparison:**

| Feature | NSIS (EXE) | WiX (MSI) |
|---------|------------|-----------|
| Format | Executable | Windows Installer |
| Size | Smaller | Larger |
| Feature Selection | Components | Features |
| Silent Install | Yes | Yes (native) |
| Logging | Limited | Full MSI logging |
| Group Policy | No | Yes |
| Repair/Modify | Limited | Full support |
| Best For | Individual users | Corporate deployment |

### Option 2: Building from Source

For developers who want to build from source:

#### Installing Visual Studio

1. Download Visual Studio Community (free) or Professional from [visualstudio.microsoft.com](https://visualstudio.microsoft.com/)
2. During installation, select:
   - "Desktop development with C++"
   - Windows 10/11 SDK
3. Optional: Add ARM64 tools for cross-compilation

#### Installing CMake

1. Download from [cmake.org](https://cmake.org/download/)
2. During installation, select "Add CMake to system PATH"
3. Verify installation:
   ```cmd
   cmake --version
   ```

#### Installing NSIS (Optional - for creating NSIS installers)

1. Download from [nsis.sourceforge.io](https://nsis.sourceforge.io/)
2. Install with default options
3. NSIS will be available at `C:\Program Files (x86)\NSIS\makensis.exe`

#### Installing WiX Toolset (Optional - for creating MSI installers)

1. Download from [wixtoolset.org](https://wixtoolset.org/releases/)
2. Download WiX Toolset v3.11 or later
3. Install with default options
4. WiX will be available at `C:\Program Files (x86)\WiX Toolset v3.11\bin`
5. The build script will automatically find it

## Building the Project

### Method 1: Using Build Scripts (Recommended)

#### Build for x64:
```cmd
build-x64.bat
```

#### Build for x86:
```cmd
build-x86.bat
```

#### Build for ARM64:
```cmd
build-arm64.bat
```

#### Build all architectures:
```cmd
build-all.bat
```

#### Build installer:
```cmd
build-installer.bat
```

**Requirements:**
- NSIS must be installed
- x64 Release build must be completed first
- Optionally complete x86 and ARM64 builds for multi-architecture installer

**Output:**
- `WFP_IPSEC_Setup_1.0.0.exe` - Windows installer package

The NSIS installer includes:
- Architecture detection
- Component selection
- Firewall configuration
- Start Menu and Desktop shortcuts
- PATH environment variable modification
- Complete uninstallation support

#### Build WiX/MSI installer:
```cmd
build-wix-installer.bat
```

**Requirements:**
- WiX Toolset v3.11 or later must be installed
- x64 Release build must be completed first
- Creates a feature-based MSI installer

**Output:**
- `WFP_IPSEC.msi` - Windows Installer package

The WiX/MSI installer includes:
- Feature-based installation (choose Client, Server, or both)
- Optional source code installation
- Optional firewall configuration
- Start Menu and Desktop shortcuts
- Full MSI repair and modify support
- Corporate deployment support (Group Policy)
- Silent installation with msiexec
- Detailed installation logging

### Method 2: Using Visual Studio

1. Open `WFP_IPSEC.sln` in Visual Studio
2. Select configuration:
   - Configuration: `Debug` or `Release`
   - Platform: `x86`, `x64`, or `ARM64`
3. Build > Build Solution (F7)

### Method 3: Using CMake Command Line

```cmd
# Create build directory
mkdir build\x64
cd build\x64

# Configure
cmake ..\.. -G "Visual Studio 17 2022" -A x64

# Build
cmake --build . --config Release

# Return to root
cd ..\..
```

### Build Output

After building, executables are located in:
- **CMake builds**: `build\{arch}\bin\{config}\`
- **Visual Studio builds**: `bin\{platform}\{config}\`

Where:
- `{arch}` = x86, x64, or arm64
- `{platform}` = Win32, x64, or ARM64
- `{config}` = Debug or Release

## Configuration

### Port Configuration

Default port: **54321**

To change the port:
- **Server**: `server.exe [port]`
- **Client**: `client.exe [server_ip] [port]`

Examples:
```cmd
# Server on custom port
server.exe 12345

# Client connecting via IPv4
client.exe 127.0.0.1 12345

# Client connecting via IPv6
client.exe ::1 12345
client.exe fe80::1 12345
client.exe 2001:db8::1 12345
```

### IPv4 and IPv6 Support

The application is **dual-stack** and supports both IPv4 and IPv6:

- The server automatically listens on both IPv4 and IPv6
- The client automatically uses the appropriate protocol based on the address
- WFP filters are created for both IPv4 and IPv6 layers
- All features work identically on both protocols

**Common IPv6 addresses:**
- `::1` - IPv6 loopback (equivalent to 127.0.0.1)
- `fe80::xxxx` - Link-local addresses
- `2001:db8::xxxx` - Global unicast (documentation example)

### Firewall Configuration

#### Windows Firewall

Allow the applications through Windows Firewall:

```cmd
# Allow server (run as Administrator)
netsh advfirewall firewall add rule name="WFP IPsec Server" dir=in action=allow program="C:\path\to\server.exe" enable=yes

# Allow client
netsh advfirewall firewall add rule name="WFP IPsec Client" dir=in action=allow program="C:\path\to\client.exe" enable=yes
```

Or use Windows Defender Firewall GUI:
1. Open Windows Defender Firewall
2. Advanced settings
3. Inbound Rules > New Rule
4. Program > Browse to exe > Allow connection

## Running the Applications

### Starting the Server

**Important**: The server requires administrator privileges for IPsec configuration.

#### Run as Administrator:
```cmd
# Right-click Command Prompt > Run as Administrator
cd C:\path\to\WFP_IPSEC
build\x64\bin\Release\server_x64.exe
```

Or with custom port:
```cmd
server_x64.exe 12345
```

### Starting the Client

The client can run with normal user privileges:

```cmd
# Connect to localhost
client_x64.exe

# Connect to specific server
client_x64.exe 192.168.1.100 12345
```

### Basic Usage

1. Start the server (as Administrator)
2. Start one or more clients
3. Type messages in the client
4. Press Enter to send
5. Server will echo messages back
6. Type `quit`, `exit`, or `q` to disconnect

### Example Session

**Server:**
```
===========================================
  WFP IPsec Server
  Secure Network Communication Server
===========================================

Server port: 54321
IPsec initialized successfully on port 54321

Server listening on port 54321
Waiting for client connections... (Press Ctrl+C to stop)

Client connected from 127.0.0.1:50234
Received from client: Hello, server!
Client disconnected or error receiving message
Client connection closed
```

**Client:**
```
===========================================
  WFP IPsec Client
  Secure Network Communication Client
===========================================

Connecting to server: 127.0.0.1:54321
Connecting to server...
Connected to server successfully!

Type messages to send (or 'quit' to exit):
-------------------------------------------
> Hello, server!
Server: Server echo: Hello, server!
> quit
Disconnecting...

Client disconnected.
```

## IPsec and WFP Details

### Windows Filtering Platform (WFP)

WFP is a Windows API for filtering network traffic. This project uses WFP to:
- Create security filters for specific ports
- Integrate with IPsec policies
- Manage secure connections

### IPsec Configuration

The application configures IPsec with:
- **Mode**: Transport mode (for local/LAN communication)
- **Encryption**: AES-256 (when properly configured)
- **Authentication**: HMAC-SHA256
- **Key Exchange**: IKEv2 protocol

### Administrator Privileges

Administrator privileges are required for:
- Opening WFP engine (`FwpmEngineOpen0`)
- Adding WFP filters (`FwpmFilterAdd0`)
- Configuring IPsec policies

Without admin privileges:
- The server will run in "insecure mode"
- Basic TCP communication still works
- IPsec encryption is not active
- A warning is displayed

### Security Layers

The application operates at the following security layers:
1. **Transport Layer**: TCP sockets for reliable communication
2. **WFP Layer**: `FWPM_LAYER_ALE_AUTH_RECV_ACCEPT_V4` for filtering
3. **IPsec Layer**: Encryption and authentication (when enabled)

## Troubleshooting

### Build Issues

#### CMake not found
```
ERROR: CMake is not found in PATH
```
**Solution**: Install CMake and add to PATH, or reinstall with "Add to PATH" option.

#### Windows SDK not found
```
error MSB8036: The Windows SDK version X was not found
```
**Solution**:
1. Open Visual Studio Installer
2. Modify installation
3. Add Windows 10/11 SDK

#### ARM64 build tools missing
```
ERROR: CMake configuration failed (ARM64)
```
**Solution**: Install ARM64 build tools in Visual Studio, or skip ARM64 builds.

### Runtime Issues

#### Access Denied (Server)
```
ERROR: Failed to open WFP engine: 5
```
**Solution**: Run the server as Administrator:
- Right-click Command Prompt > Run as Administrator
- Or right-click server.exe > Run as Administrator

#### Connection Refused (Client)
```
ERROR: Failed to connect to server (Error code: 10061)
```
**Solutions**:
1. Verify server is running
2. Check firewall settings
3. Verify correct IP address and port
4. Test with `127.0.0.1` for local testing

#### Port Already in Use
```
ERROR: Failed to bind socket (Error code: 10048)
```
**Solutions**:
1. Another application is using the port
2. Previous instance didn't close properly
3. Use a different port: `server.exe 54322`

#### IPsec Not Working

**Symptoms**: No IPsec initialization message

**Solutions**:
1. Run server as Administrator
2. Check Windows Firewall settings
3. Verify WFP service is running:
   ```cmd
   sc query BFE
   ```
4. Restart Base Filtering Engine:
   ```cmd
   net stop BFE && net start BFE
   ```

### Network Issues

#### Firewall Blocking

**Symptoms**: Client cannot connect, timeout errors

**Solutions**:
1. Add firewall rules (see Configuration section)
2. Temporarily disable firewall for testing (not recommended for production)
3. Check third-party firewall/antivirus

#### Connection Drops

**Symptoms**: Connection works briefly then disconnects

**Solutions**:
1. Check network stability
2. Verify both applications are running
3. Check system logs for errors
4. Try increasing timeout values (requires code modification)

## Advanced Usage

### Multiple Clients

The current implementation handles one client at a time. For multiple concurrent clients, the server would need threading support.

To connect multiple clients sequentially:
1. First client connects and communicates
2. First client disconnects (type `quit`)
3. Second client can then connect

### Remote Connections

To connect from remote machines:

1. **Server side**:
   - Note server's IP address: `ipconfig`
   - Ensure firewall allows connections
   - Run server as Administrator

2. **Client side**:
   ```cmd
   client.exe [server_ip] [port]
   ```

### Custom Protocol Development

The protocol uses a simple length-prefixed format:
```
[4 bytes: length][N bytes: UTF-8 data]
```

To extend the protocol, modify:
- `SendMessage()` in `src/common.c`
- `ReceiveMessage()` in `src/common.c`

## Security Considerations

### Current Implementation

This is a **demonstration/educational project**. For production use, consider:

1. **Key Management**: Replace hardcoded keys with proper key exchange (IKEv2, TLS)
2. **Authentication**: Add user authentication mechanisms
3. **Certificate-based IPsec**: Use certificate-based authentication
4. **Input Validation**: Add more rigorous input sanitization
5. **Logging**: Implement secure logging for audit trails
6. **Error Handling**: Improve error messages without leaking sensitive info

### Network Security

1. Use on trusted networks only
2. Monitor connections and traffic
3. Regular security updates
4. Implement rate limiting for production
5. Consider using VPN for remote connections

### Administrator Privileges

The server requires admin privileges for IPsec. This means:
- Run only trusted code as admin
- Audit the source code before building
- Keep executables in secure locations
- Use User Account Control (UAC) properly

## FAQ

### Q: Do I need administrator privileges for the client?
**A**: No, only the server requires admin privileges for IPsec configuration.

### Q: Can I run this on older Windows versions?
**A**: Windows 10 (1809+) is recommended. Older versions may work but are untested.

### Q: Why isn't IPsec working?
**A**: Most likely the server isn't running as Administrator. Check the console for warnings.

### Q: Can I use this in production?
**A**: This is a demonstration project. For production, add proper key management, authentication, and security hardening.

### Q: How do I verify IPsec is active?
**A**: Check the server console for "IPsec initialized successfully" message. You can also use `netsh ipsec` commands to view policies.

### Q: What's the maximum message size?
**A**: Currently limited to 1MB (configurable in `common.h`: `MAX_MESSAGE_SIZE`)

### Q: Can I build for older Visual Studio versions?
**A**: Yes, modify the platform toolset in the `.vcxproj` files or CMakeLists.txt.

### Q: How do I contribute?
**A**: Follow standard practices: test your changes, maintain coding style, and update documentation.

### Q: Is IPv6 supported?
**A**: Yes! The application supports both IPv4 and IPv6 (dual-stack). The server listens on both protocols, and the client automatically uses whichever is appropriate for the address provided.

## Continuous Integration (AppVeyor)

This project uses AppVeyor for automated CI/CD:

### Features

1. **Automatic Builds**: Every commit triggers builds for all architectures
2. **Multi-Architecture**: x86, x64, and ARM64 builds in parallel
3. **Multiple Configurations**: Both Debug and Release builds
4. **Artifact Collection**: Binaries and symbols automatically archived
5. **Installer Generation**: Release builds automatically create the Windows installer
6. **GitHub Integration**: Automatic releases for tagged commits

### Setting Up AppVeyor

1. **Sign up** at [appveyor.com](https://www.appveyor.com/)
2. **Connect GitHub repository**
3. **Configure** `appveyor.yml` (already included)
4. **Add encrypted GitHub token** (for releases):
   ```bash
   # Use AppVeyor's encryption tool
   # Update the auth_token in appveyor.yml
   ```

### Build Matrix

The CI builds in the following matrix:

| Platform | Debug | Release | Installer |
|----------|-------|---------|-----------|
| x86      | ✓     | ✓       | -         |
| x64      | ✓     | ✓       | ✓         |
| ARM64    | ✓     | ✓       | -         |

### Viewing Build Results

- **Build Status Badge**: See README.md
- **Artifacts**: Available in AppVeyor project page
- **Logs**: Full build logs for troubleshooting

### Skip CI Builds

To skip CI for documentation changes:
```bash
git commit -m "Update docs [skip ci]"
```

## API Documentation

The project includes comprehensive API documentation generated with Doxygen.

### Prerequisites

1. **Install Doxygen**:
   - Download from [doxygen.nl](https://www.doxygen.nl/download.html)
   - Windows installer available
   - Add to PATH during installation

2. **Verify Installation**:
   ```cmd
   doxygen --version
   ```

### Generating Documentation

#### Method 1: Using Script
```cmd
generate-docs.bat
```

The script will:
- Check for Doxygen installation
- Generate HTML documentation
- Automatically open in your browser

#### Method 2: Manual Generation
```cmd
doxygen Doxyfile
```

### Viewing Documentation

After generation, open:
```
docs\html\index.html
```

The documentation includes:
- **Modules**: Grouped functionality (Network, IPsec, Utilities, etc.)
- **Files**: Source and header file documentation
- **Data Structures**: IPsecContext and other structures
- **Functions**: Detailed function documentation with parameters
- **Source Code**: Browseable source with cross-references

### Documentation Features

**Organized by Module:**
- Network Functions - Winsock initialization and cleanup
- Utility Functions - String conversion and output
- Protocol Functions - Message send/receive
- IPsec/WFP Management - Security configuration

**Search Functionality:**
- Full-text search of all documentation
- Quick navigation to specific functions

**Cross-References:**
- Function call graphs
- Include dependency graphs
- "Used by" and "Uses" relationships

### Publishing Documentation

To publish documentation online (GitHub Pages):

1. **Generate documentation**:
   ```cmd
   generate-docs.bat
   ```

2. **Copy to gh-pages branch**:
   ```cmd
   git checkout -b gh-pages
   git add docs\html
   git commit -m "Update API documentation"
   git push origin gh-pages
   ```

3. **Enable GitHub Pages**:
   - Go to repository Settings > Pages
   - Select gh-pages branch
   - Documentation available at: `https://yourusername.github.io/wfp-ipsec/`

### Doxygen Configuration

The `Doxyfile` is pre-configured with:
- **Optimized for C**: C-specific output formatting
- **Extracts All**: Documents all functions, even without comments
- **Source Browsing**: Includes source code in docs
- **Search Engine**: Enables searchable documentation
- **Markdown Support**: README.md included as main page

### Customizing Documentation

Edit `Doxyfile` to customize:
```
PROJECT_NAME      = "Your Project Name"
PROJECT_NUMBER    = 1.0.0
PROJECT_BRIEF     = "Your description"
OUTPUT_DIRECTORY  = docs
```

Common customizations:
- Add project logo: `PROJECT_LOGO = path/to/logo.png`
- Change theme: `HTML_COLORSTYLE_HUE = 220`
- Enable LaTeX output: `GENERATE_LATEX = YES`

## Additional Resources

### Microsoft Documentation
- [Windows Filtering Platform](https://docs.microsoft.com/en-us/windows/win32/fwp/windows-filtering-platform-start-page)
- [IPsec Documentation](https://docs.microsoft.com/en-us/windows/security/threat-protection/windows-firewall/securing-end-to-end-ipsec-connections)
- [Winsock Programming](https://docs.microsoft.com/en-us/windows/win32/winsock/windows-sockets-start-page-2)

### Tools
- **Wireshark**: Network protocol analyzer for debugging
- **netsh**: Windows command-line networking utility
- **Event Viewer**: Check system logs for WFP/IPsec events

### Commands
```cmd
# View IPsec policies
netsh ipsec static show all

# View WFP filters
netsh wfp show filters

# View firewall rules
netsh advfirewall firewall show rule name=all
```

## Support

For issues, questions, or contributions:
- Check this HELP.md file
- Review README.md for quick start
- Examine source code comments
- Check Windows Event Viewer for system errors

## License

This project is licensed under the Apache License 2.0. See LICENSE file for details.
