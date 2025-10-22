; NSIS Installer Script for WFP_IPSEC
; Copyright 2025 - Licensed under Apache 2.0
;
; This script creates an installer for the WFP IPsec network communication system
; Supports x86, x64, and ARM64 architectures

;--------------------------------
; Includes

!include "MUI2.nsh"
!include "x64.nsh"
!include "LogicLib.nsh"

;--------------------------------
; General Configuration

; Application name and version
!define PRODUCT_NAME "WFP IPsec Network Communication"
!define PRODUCT_VERSION "1.0.0"
!define PRODUCT_PUBLISHER "WFP_IPSEC Project"
!define PRODUCT_WEB_SITE "https://github.com/yourusername/wfp-ipsec"
!define PRODUCT_UNINST_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}"
!define PRODUCT_UNINST_ROOT_KEY "HKLM"

; Installer name and output
Name "${PRODUCT_NAME} ${PRODUCT_VERSION}"
OutFile "WFP_IPSEC_Setup_${PRODUCT_VERSION}.exe"

; Default installation directory
InstallDir "$PROGRAMFILES64\WFP_IPSEC"
InstallDirRegKey HKLM "Software\WFP_IPSEC" "Install_Dir"

; Request administrator privileges
RequestExecutionLevel admin

; Compression
SetCompressor /SOLID lzma

; Branding
BrandingText "${PRODUCT_NAME} ${PRODUCT_VERSION}"

;--------------------------------
; Interface Settings

!define MUI_ABORTWARNING
!define MUI_ICON "${NSISDIR}\Contrib\Graphics\Icons\modern-install.ico"
!define MUI_UNICON "${NSISDIR}\Contrib\Graphics\Icons\modern-uninstall.ico"
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_BITMAP "${NSISDIR}\Contrib\Graphics\Header\nsis.bmp"
!define MUI_WELCOMEFINISHPAGE_BITMAP "${NSISDIR}\Contrib\Graphics\Wizard\win.bmp"

;--------------------------------
; Pages

; Installer pages
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "LICENSE"
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES

!define MUI_FINISHPAGE_NOAUTOCLOSE
!define MUI_FINISHPAGE_RUN
!define MUI_FINISHPAGE_RUN_TEXT "View README"
!define MUI_FINISHPAGE_RUN_FUNCTION "LaunchReadme"
!define MUI_FINISHPAGE_SHOWREADME "$INSTDIR\HELP.md"
!define MUI_FINISHPAGE_SHOWREADME_TEXT "View Help Documentation"
!insertmacro MUI_PAGE_FINISH

; Uninstaller pages
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

;--------------------------------
; Languages

!insertmacro MUI_LANGUAGE "English"

;--------------------------------
; Version Information

VIProductVersion "1.0.0.0"
VIAddVersionKey "ProductName" "${PRODUCT_NAME}"
VIAddVersionKey "ProductVersion" "${PRODUCT_VERSION}"
VIAddVersionKey "CompanyName" "${PRODUCT_PUBLISHER}"
VIAddVersionKey "LegalCopyright" "Copyright 2025 - Apache 2.0 License"
VIAddVersionKey "FileDescription" "WFP IPsec Network Communication Installer"
VIAddVersionKey "FileVersion" "${PRODUCT_VERSION}"

;--------------------------------
; Installer Sections

Section "Core Files" SecCore
  SectionIn RO  ; Read-only (always installed)

  SetOutPath "$INSTDIR"

  ; Detect system architecture and install appropriate binaries
  ${If} ${RunningX64}
    ; 64-bit Windows
    DetailPrint "Installing x64 binaries..."
    File /oname=server.exe "build\x64\bin\Release\server_x64.exe"
    File /oname=client.exe "build\x64\bin\Release\client_x64.exe"
  ${Else}
    ; 32-bit Windows
    DetailPrint "Installing x86 binaries..."
    File /oname=server.exe "build\x86\bin\Release\server_x86.exe"
    File /oname=client.exe "build\x86\bin\Release\client_x86.exe"
  ${EndIf}

  ; Install documentation
  File "README.md"
  File "HELP.md"
  File "LICENSE"

  ; Write installation directory to registry
  WriteRegStr HKLM "Software\WFP_IPSEC" "Install_Dir" "$INSTDIR"

  ; Write uninstall information
  WriteRegStr ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "DisplayName" "${PRODUCT_NAME}"
  WriteRegStr ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "DisplayVersion" "${PRODUCT_VERSION}"
  WriteRegStr ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "Publisher" "${PRODUCT_PUBLISHER}"
  WriteRegStr ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "URLInfoAbout" "${PRODUCT_WEB_SITE}"
  WriteRegStr ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "DisplayIcon" "$INSTDIR\server.exe"
  WriteRegStr ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "UninstallString" "$INSTDIR\Uninstall.exe"
  WriteRegDWORD ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "NoModify" 1
  WriteRegDWORD ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}" "NoRepair" 1

  ; Create uninstaller
  WriteUninstaller "$INSTDIR\Uninstall.exe"

SectionEnd

Section "Start Menu Shortcuts" SecStartMenu
  CreateDirectory "$SMPROGRAMS\WFP IPsec"

  ; Create shortcuts with proper elevation for server
  CreateShortcut "$SMPROGRAMS\WFP IPsec\Server (Run as Admin).lnk" "$INSTDIR\server.exe" "" "$INSTDIR\server.exe" 0 SW_SHOWNORMAL "" "WFP IPsec Server (Requires Admin)"

  ; Client doesn't need elevation
  CreateShortcut "$SMPROGRAMS\WFP IPsec\Client.lnk" "$INSTDIR\client.exe" "" "$INSTDIR\client.exe" 0

  ; Documentation shortcuts
  CreateShortcut "$SMPROGRAMS\WFP IPsec\README.lnk" "$INSTDIR\README.md"
  CreateShortcut "$SMPROGRAMS\WFP IPsec\Help.lnk" "$INSTDIR\HELP.md"

  ; Uninstaller shortcut
  CreateShortcut "$SMPROGRAMS\WFP IPsec\Uninstall.lnk" "$INSTDIR\Uninstall.exe"

SectionEnd

Section "Desktop Shortcuts" SecDesktop
  ; Server shortcut with admin elevation
  CreateShortcut "$DESKTOP\WFP IPsec Server.lnk" "$INSTDIR\server.exe" "" "$INSTDIR\server.exe" 0 SW_SHOWNORMAL "" "WFP IPsec Server (Requires Admin)"

  ; Client shortcut
  CreateShortcut "$DESKTOP\WFP IPsec Client.lnk" "$INSTDIR\client.exe" "" "$INSTDIR\client.exe" 0

SectionEnd

Section "Add to PATH" SecPath
  ; Add installation directory to system PATH
  EnVar::SetHKLM
  EnVar::AddValue "PATH" "$INSTDIR"
  Pop $0
  DetailPrint "Added to PATH: $0"
SectionEnd

Section "Windows Firewall Rules" SecFirewall
  ; Add firewall rules for the applications
  DetailPrint "Adding Windows Firewall rules..."

  nsExec::ExecToLog 'netsh advfirewall firewall add rule name="WFP IPsec Server" dir=in action=allow program="$INSTDIR\server.exe" enable=yes'
  Pop $0

  nsExec::ExecToLog 'netsh advfirewall firewall add rule name="WFP IPsec Client" dir=in action=allow program="$INSTDIR\client.exe" enable=yes'
  Pop $0

  DetailPrint "Firewall rules added"
SectionEnd

Section "Source Code" SecSource
  SetOutPath "$INSTDIR\src"

  File /r "src\*.c"
  File /r "include\*.h"
  File "CMakeLists.txt"
  File "*.vcxproj"
  File "*.sln"
  File "*.bat"

SectionEnd

;--------------------------------
; Section Descriptions

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
  !insertmacro MUI_DESCRIPTION_TEXT ${SecCore} "Core application files (required)"
  !insertmacro MUI_DESCRIPTION_TEXT ${SecStartMenu} "Create Start Menu shortcuts"
  !insertmacro MUI_DESCRIPTION_TEXT ${SecDesktop} "Create Desktop shortcuts"
  !insertmacro MUI_DESCRIPTION_TEXT ${SecPath} "Add installation directory to system PATH"
  !insertmacro MUI_DESCRIPTION_TEXT ${SecFirewall} "Add Windows Firewall rules for the applications"
  !insertmacro MUI_DESCRIPTION_TEXT ${SecSource} "Install source code and build scripts"
!insertmacro MUI_FUNCTION_DESCRIPTION_END

;--------------------------------
; Uninstaller Section

Section "Uninstall"
  ; Remove files
  Delete "$INSTDIR\server.exe"
  Delete "$INSTDIR\client.exe"
  Delete "$INSTDIR\README.md"
  Delete "$INSTDIR\HELP.md"
  Delete "$INSTDIR\LICENSE"
  Delete "$INSTDIR\Uninstall.exe"

  ; Remove source code if installed
  RMDir /r "$INSTDIR\src"
  RMDir /r "$INSTDIR\include"
  Delete "$INSTDIR\*.cmake"
  Delete "$INSTDIR\*.vcxproj"
  Delete "$INSTDIR\*.sln"
  Delete "$INSTDIR\*.bat"

  ; Remove shortcuts
  RMDir /r "$SMPROGRAMS\WFP IPsec"
  Delete "$DESKTOP\WFP IPsec Server.lnk"
  Delete "$DESKTOP\WFP IPsec Client.lnk"

  ; Remove installation directory
  RMDir "$INSTDIR"

  ; Remove firewall rules
  nsExec::ExecToLog 'netsh advfirewall firewall delete rule name="WFP IPsec Server"'
  nsExec::ExecToLog 'netsh advfirewall firewall delete rule name="WFP IPsec Client"'

  ; Remove from PATH
  EnVar::SetHKLM
  EnVar::DeleteValue "PATH" "$INSTDIR"

  ; Remove registry keys
  DeleteRegKey ${PRODUCT_UNINST_ROOT_KEY} "${PRODUCT_UNINST_KEY}"
  DeleteRegKey HKLM "Software\WFP_IPSEC"

SectionEnd

;--------------------------------
; Functions

Function .onInit
  ; Check for administrator privileges
  UserInfo::GetAccountType
  Pop $0
  ${If} $0 != "admin"
    MessageBox MB_ICONSTOP "Administrator privileges required!"
    SetErrorLevel 740 ; ERROR_ELEVATION_REQUIRED
    Quit
  ${EndIf}

  ; Check Windows version (Windows 10 or later)
  ${IfNot} ${AtLeastWin10}
    MessageBox MB_ICONSTOP "This application requires Windows 10 or later."
    Quit
  ${EndIf}
FunctionEnd

Function LaunchReadme
  ExecShell "open" "$INSTDIR\README.md"
FunctionEnd

Function un.onInit
  ; Confirmation
  MessageBox MB_ICONQUESTION|MB_YESNO|MB_DEFBUTTON2 "Are you sure you want to uninstall ${PRODUCT_NAME}?" IDYES +2
  Abort
FunctionEnd

Function un.onUninstSuccess
  MessageBox MB_ICONINFORMATION|MB_OK "${PRODUCT_NAME} has been successfully uninstalled."
FunctionEnd
