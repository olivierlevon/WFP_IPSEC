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
#include "ipsec_wfp.h"

static volatile bool g_Running = true;

BOOL WINAPI ConsoleHandler(DWORD signal)
{
    if (signal == CTRL_C_EVENT || signal == CTRL_BREAK_EVENT)
    {
        PrintInfo(L"\nDisconnecting...\n");
        g_Running = false;
        return TRUE;
    }
    return FALSE;
}

int wmain(int argc, wchar_t* argv[])
{
    SOCKET connectSocket = INVALID_SOCKET;
    IPsecContext ipsecContext = { 0 };
    int exitCode = 0;
    char serverAddress[256] = DEFAULT_SERVER;
    char portStr[16] = DEFAULT_PORT;
    unsigned short port = (unsigned short)atoi(DEFAULT_PORT);

    // Print banner
    PrintInfo(L"===========================================\n");
    PrintInfo(L"  WFP IPsec Client\n");
    PrintInfo(L"  Secure Network Communication Client\n");
    PrintInfo(L"===========================================\n\n");

    // Parse command line arguments
    if (argc > 1)
    {
        WideToUtf8(argv[1], serverAddress, sizeof(serverAddress));
    }
    if (argc > 2)
    {
        port = (unsigned short)_wtoi(argv[2]);
        snprintf(portStr, sizeof(portStr), "%u", port);
    }

    PrintInfo(L"Connecting to server: %S:%u\n", serverAddress, port);

    // Initialize Winsock
    if (!InitializeWinsock())
    {
        return 1;
    }

    // Initialize IPsec (client doesn't require admin privileges for basic connection)
    InitializeIPsec(&ipsecContext, port, false);

    // Set up console handler
    SetConsoleCtrlHandler(ConsoleHandler, TRUE);

    // Resolve server address (supports both IPv4 and IPv6)
    struct addrinfo hints = { 0 };
    struct addrinfo* result = NULL;

    hints.ai_family = AF_UNSPEC;  // Support both IPv4 and IPv6
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    int iResult = getaddrinfo(serverAddress, portStr, &hints, &result);
    if (iResult != 0)
    {
        PrintInfo(L"getaddrinfo failed: %d\n", iResult);
        exitCode = 1;
        goto cleanup;
    }

    // Create socket
    connectSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (connectSocket == INVALID_SOCKET)
    {
        PrintError(L"Failed to create socket");
        freeaddrinfo(result);
        exitCode = 1;
        goto cleanup;
    }

    // Connect to server
    PrintInfo(L"Connecting to server...\n");
    iResult = connect(connectSocket, result->ai_addr, (int)result->ai_addrlen);
    freeaddrinfo(result);

    if (iResult == SOCKET_ERROR)
    {
        PrintError(L"Failed to connect to server");
        closesocket(connectSocket);
        connectSocket = INVALID_SOCKET;
        exitCode = 1;
        goto cleanup;
    }

    PrintInfo(L"Connected to server successfully!\n");
    PrintInfo(L"\nType messages to send (or 'quit' to exit):\n");
    PrintInfo(L"-------------------------------------------\n");

    // Main communication loop
    while (g_Running)
    {
        // Read user input
        wchar_t inputBuffer[BUFFER_SIZE];
        PrintInfo(L"> ");
        if (!fgetws(inputBuffer, BUFFER_SIZE, stdin))
        {
            break;
        }

        // Remove trailing newline
        size_t len = wcslen(inputBuffer);
        if (len > 0 && inputBuffer[len - 1] == L'\n')
        {
            inputBuffer[len - 1] = L'\0';
            len--;
        }

        // Check for empty input
        if (len == 0)
        {
            continue;
        }

        // Check for quit command
        if (IsQuitCommand(inputBuffer))
        {
            PrintInfo(L"Disconnecting...\n");
            break;
        }

        // Convert to UTF-8
        char utf8Buffer[BUFFER_SIZE];
        if (!WideToUtf8(inputBuffer, utf8Buffer, sizeof(utf8Buffer)))
        {
            PrintError(L"Failed to convert message to UTF-8");
            continue;
        }

        // Send message
        if (!SendNetMessage(connectSocket, utf8Buffer, strlen(utf8Buffer)))
        {
            PrintError(L"Failed to send message");
            break;
        }

        // Receive response
        char responseBuffer[BUFFER_SIZE];
        size_t bytesReceived;
        if (!ReceiveNetMessage(connectSocket, responseBuffer, sizeof(responseBuffer), &bytesReceived))
        {
            PrintError(L"Failed to receive response");
            break;
        }

        // Convert response to wide string and display
        wchar_t wideResponse[BUFFER_SIZE];
        if (Utf8ToWide(responseBuffer, wideResponse, BUFFER_SIZE))
        {
            PrintInfo(L"Server: %s\n", wideResponse);
        }
    }

cleanup:
    if (connectSocket != INVALID_SOCKET)
    {
        closesocket(connectSocket);
    }

    CleanupIPsec(&ipsecContext);
    CleanupWinsock();

    PrintInfo(L"\nClient disconnected.\n");
    return exitCode;
}
