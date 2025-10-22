/**
 * @file common.h
 * @brief Common utilities and network functions for WFP IPsec communication
 * @author WFP_IPSEC Project
 * @version 1.0.0
 * @date 2025
 * @copyright Copyright 2025 - Licensed under Apache License 2.0
 *
 * This file provides common network initialization, Unicode string conversion,
 * message sending/receiving with length-prefixed protocol, and utility functions
 * for both client and server applications.
 *
 * @section protocol Network Protocol
 * The communication protocol uses a simple length-prefixed format:
 * - 4 bytes: Message length (uint32_t, little-endian)
 * - N bytes: UTF-8 encoded message content
 *
 * @section features Key Features
 * - Winsock initialization and cleanup
 * - UTF-8 to Unicode conversion (and vice versa)
 * - Length-prefixed message protocol
 * - Error reporting with Windows error codes
 * - IPv4 and IPv6 support
 */

#ifndef COMMON_H
#define COMMON_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#pragma comment(lib, "ws2_32.lib")

/** @defgroup config Configuration Constants
 * @brief Default configuration values
 * @{
 */

/** @brief Default server port (narrow string for network functions) */
#define DEFAULT_PORT "54321"

/** @brief Default server port (wide string for Windows functions) */
#define DEFAULT_PORT_W L"54321"

/** @brief Default server address (IPv4 loopback) */
#define DEFAULT_SERVER "127.0.0.1"

/** @brief Buffer size for messages and temporary storage */
#define BUFFER_SIZE 4096

/** @brief Maximum message size (1MB) to prevent memory exhaustion */
#define MAX_MESSAGE_SIZE (1024 * 1024)

/** @} */ // end of config group

/** @defgroup network Network Functions
 * @brief Network initialization and communication functions
 * @{
 */

/**
 * @brief Initialize Windows Sockets subsystem
 *
 * Initializes Winsock 2.2 for network communication. This function must be
 * called before any socket operations.
 *
 * @return true on successful initialization, false on failure
 * @retval true Winsock initialized successfully
 * @retval false WSAStartup failed
 *
 * @see CleanupWinsock()
 * @note Call CleanupWinsock() when done with network operations
 */
bool InitializeWinsock(void);

/**
 * @brief Cleanup Windows Sockets subsystem
 *
 * Cleans up Winsock resources. Should be called before application termination.
 *
 * @see InitializeWinsock()
 * @note Call this even if InitializeWinsock() failed
 */
void CleanupWinsock(void);

/** @} */ // end of network group

/** @defgroup utils Utility Functions
 * @brief String conversion and output utilities
 * @{
 */

/**
 * @brief Print error message with Windows error code
 *
 * Retrieves the last Windows error using GetLastError() and formats it with
 * FormatMessage(). Displays both the error message and error code.
 *
 * @param[in] message User-friendly error message to display
 *
 * @note Uses FormatMessage() to get system error description
 * @warning Automatically retrieves GetLastError(), call immediately after error
 */
void PrintError(const wchar_t* message);

/**
 * @brief Print formatted information message
 *
 * Prints a formatted wide-character string to standard output.
 * Supports printf-style format specifiers.
 *
 * @param[in] format Format string (wide char), printf-style
 * @param[in] ... Variable arguments matching format specifiers
 *
 * @note Uses vwprintf() internally
 */
void PrintInfo(const wchar_t* format, ...);

/**
 * @brief Convert UTF-8 string to wide string (Unicode)
 *
 * Converts a UTF-8 encoded string to UTF-16 (Windows wide character format).
 * Useful for converting network messages to Windows display strings.
 *
 * @param[in] utf8 Input UTF-8 string (null-terminated)
 * @param[out] wideStr Output wide string buffer
 * @param[in] wideStrSize Size of output buffer in wide characters
 *
 * @return true on successful conversion, false on failure
 * @retval true Conversion succeeded
 * @retval false Invalid parameters or conversion error
 *
 * @see WideToUtf8()
 * @note Uses MultiByteToWideChar() with CP_UTF8
 */
bool Utf8ToWide(const char* utf8, wchar_t* wideStr, size_t wideStrSize);

/**
 * @brief Convert wide string (Unicode) to UTF-8
 *
 * Converts a UTF-16 wide string to UTF-8 encoding. Useful for converting
 * Windows input strings to network format.
 *
 * @param[in] wideStr Input wide string (null-terminated)
 * @param[out] utf8 Output UTF-8 buffer
 * @param[in] utf8Size Size of output buffer in bytes
 *
 * @return true on successful conversion, false on failure
 * @retval true Conversion succeeded
 * @retval false Invalid parameters or conversion error
 *
 * @see Utf8ToWide()
 * @note Uses WideCharToMultiByte() with CP_UTF8
 */
bool WideToUtf8(const wchar_t* wideStr, char* utf8, size_t utf8Size);

/** @} */ // end of utils group

/** @defgroup protocol Protocol Functions
 * @brief Message sending and receiving with length-prefixed protocol
 * @{
 */

/**
 * @brief Send a length-prefixed message over a socket
 *
 * Sends a message using the length-prefixed protocol:
 * 1. Sends 4-byte length prefix (little-endian uint32_t)
 * 2. Sends message data
 *
 * @param[in] socket Socket to send on (must be connected)
 * @param[in] message Message to send (UTF-8 encoded)
 * @param[in] length Length of message in bytes (max MAX_MESSAGE_SIZE)
 *
 * @return true on success, false on failure
 * @retval true Message sent completely
 * @retval false Socket error or invalid parameters
 *
 * @see ReceiveNetMessage()
 * @note Blocks until entire message is sent
 * @warning Message length must not exceed MAX_MESSAGE_SIZE
 */
bool SendNetMessage(SOCKET socket, const char* message, size_t length);

/**
 * @brief Receive a length-prefixed message from a socket
 *
 * Receives a message using the length-prefixed protocol:
 * 1. Reads 4-byte length prefix
 * 2. Reads message data based on length
 * 3. Null-terminates the received string
 *
 * @param[in] socket Socket to receive from (must be connected)
 * @param[out] buffer Buffer to store received message
 * @param[in] bufferSize Size of buffer in bytes
 * @param[out] bytesReceived Actual number of bytes received (not including null terminator)
 *
 * @return true on success, false on failure
 * @retval true Message received completely
 * @retval false Socket error, invalid length, or buffer too small
 *
 * @see SendNetMessage()
 * @note Blocks until entire message is received
 * @warning Validates message length before receiving data
 */
bool ReceiveNetMessage(SOCKET socket, char* buffer, size_t bufferSize, size_t* bytesReceived);

/** @} */ // end of protocol group

/** @defgroup commands Command Processing
 * @brief User command interpretation
 * @{
 */

/**
 * @brief Check if user input is a quit command
 *
 * Checks if the input string matches common quit commands:
 * - "quit" (case-insensitive)
 * - "exit" (case-insensitive)
 * - "q" (case-insensitive)
 *
 * @param[in] input Input string to check
 *
 * @return true if input is a quit command, false otherwise
 * @retval true User wants to quit
 * @retval false Not a quit command
 *
 * @note Comparison is case-insensitive
 */
bool IsQuitCommand(const wchar_t* input);

/** @} */ // end of commands group

#endif // COMMON_H
