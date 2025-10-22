/*
 * Copyright 2025
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "common.h"
#include <stdarg.h>

bool InitializeWinsock(void)
{
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0)
    {
        wprintf(L"WSAStartup failed with error: %d\n", result);
        return false;
    }
    return true;
}

void CleanupWinsock(void)
{
    WSACleanup();
}

void PrintError(const wchar_t* message)
{
    DWORD error = GetLastError();
    wchar_t* errorMsg = NULL;

    FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        error,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPWSTR)&errorMsg,
        0,
        NULL
    );

    if (errorMsg)
    {
        wprintf(L"ERROR: %s (Error code: %lu - %s)\n", message, error, errorMsg);
        LocalFree(errorMsg);
    }
    else
    {
        wprintf(L"ERROR: %s (Error code: %lu)\n", message, error);
    }
}

void PrintInfo(const wchar_t* format, ...)
{
    va_list args;
    va_start(args, format);
    vwprintf(format, args);
    va_end(args);
}

bool Utf8ToWide(const char* utf8, wchar_t* wideStr, size_t wideStrSize)
{
    if (!utf8 || !wideStr || wideStrSize == 0)
    {
        return false;
    }

    int result = MultiByteToWideChar(
        CP_UTF8,
        0,
        utf8,
        -1,
        wideStr,
        (int)wideStrSize
    );

    return result > 0;
}

bool WideToUtf8(const wchar_t* wideStr, char* utf8, size_t utf8Size)
{
    if (!wideStr || !utf8 || utf8Size == 0)
    {
        return false;
    }

    int result = WideCharToMultiByte(
        CP_UTF8,
        0,
        wideStr,
        -1,
        utf8,
        (int)utf8Size,
        NULL,
        NULL
    );

    return result > 0;
}

bool SendNetMessage(SOCKET socket, const char* message, size_t length)
{
    if (socket == INVALID_SOCKET || !message || length == 0 || length > MAX_MESSAGE_SIZE)
    {
        return false;
    }

    // Send length prefix (4 bytes, little-endian)
    uint32_t netLength = (uint32_t)length;
    int result = send(socket, (const char*)&netLength, sizeof(netLength), 0);
    if (result == SOCKET_ERROR)
    {
        return false;
    }

    // Send message data
    size_t totalSent = 0;
    while (totalSent < length)
    {
        result = send(socket, message + totalSent, (int)(length - totalSent), 0);
        if (result == SOCKET_ERROR)
        {
            return false;
        }
        totalSent += result;
    }

    return true;
}

bool ReceiveNetMessage(SOCKET socket, char* buffer, size_t bufferSize, size_t* bytesReceived)
{
    if (socket == INVALID_SOCKET || !buffer || bufferSize == 0 || !bytesReceived)
    {
        return false;
    }

    *bytesReceived = 0;

    // Receive length prefix
    uint32_t messageLength = 0;
    int result = recv(socket, (char*)&messageLength, sizeof(messageLength), MSG_WAITALL);
    if (result != sizeof(messageLength))
    {
        return false;
    }

    // Validate length
    if (messageLength == 0 || messageLength > MAX_MESSAGE_SIZE || messageLength >= bufferSize)
    {
        return false;
    }

    // Receive message data
    size_t totalReceived = 0;
    while (totalReceived < messageLength)
    {
        result = recv(socket, buffer + totalReceived, (int)(messageLength - totalReceived), 0);
        if (result == SOCKET_ERROR || result == 0)
        {
            return false;
        }
        totalReceived += result;
    }

    buffer[totalReceived] = '\0';
    *bytesReceived = totalReceived;

    return true;
}

bool IsQuitCommand(const wchar_t* input)
{
    if (!input)
    {
        return false;
    }

    return (_wcsicmp(input, L"quit") == 0 ||
            _wcsicmp(input, L"exit") == 0 ||
            _wcsicmp(input, L"q") == 0);
}
