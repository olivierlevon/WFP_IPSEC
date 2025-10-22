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
        PrintInfo(L"\nShutting down server...\n");
        g_Running = false;
        return TRUE;
    }
    return FALSE;
}

void HandleClient(SOCKET clientSocket)
{
    char buffer[BUFFER_SIZE];
    wchar_t wideBuffer[BUFFER_SIZE];
    size_t bytesReceived;

    struct sockaddr_storage clientAddr;
    int addrLen = sizeof(clientAddr);
    getpeername(clientSocket, (struct sockaddr*)&clientAddr, &addrLen);

    char clientIP[INET6_ADDRSTRLEN];
    wchar_t wideIP[INET6_ADDRSTRLEN];
    unsigned short clientPort = 0;

    // Handle both IPv4 and IPv6
    if (clientAddr.ss_family == AF_INET)
    {
        struct sockaddr_in* addr4 = (struct sockaddr_in*)&clientAddr;
        inet_ntop(AF_INET, &addr4->sin_addr, clientIP, INET6_ADDRSTRLEN);
        clientPort = ntohs(addr4->sin_port);
    }
    else if (clientAddr.ss_family == AF_INET6)
    {
        struct sockaddr_in6* addr6 = (struct sockaddr_in6*)&clientAddr;
        inet_ntop(AF_INET6, &addr6->sin6_addr, clientIP, INET6_ADDRSTRLEN);
        clientPort = ntohs(addr6->sin6_port);
    }

    Utf8ToWide(clientIP, wideIP, INET6_ADDRSTRLEN);
    PrintInfo(L"Client connected from %s:%d\n", wideIP, clientPort);

    while (g_Running)
    {
        // Receive message from client
        if (!ReceiveNetMessage(clientSocket, buffer, sizeof(buffer), &bytesReceived))
        {
            PrintInfo(L"Client disconnected or error receiving message\n");
            break;
        }

        // Convert to wide string for display
        if (Utf8ToWide(buffer, wideBuffer, BUFFER_SIZE))
        {
            PrintInfo(L"Received from client: %s\n", wideBuffer);

            // Check for quit command
            if (IsQuitCommand(wideBuffer))
            {
                PrintInfo(L"Client requested disconnect\n");
                break;
            }

            // Echo back to client with a prefix
            char response[BUFFER_SIZE];
            snprintf(response, sizeof(response), "Server echo: %s", buffer);

            if (!SendNetMessage(clientSocket, response, strlen(response)))
            {
                PrintError(L"Failed to send response to client");
                break;
            }
        }
    }

    closesocket(clientSocket);
    PrintInfo(L"Client connection closed\n");
}

int wmain(int argc, wchar_t* argv[])
{
    SOCKET listenSocket = INVALID_SOCKET;
    SOCKET clientSocket = INVALID_SOCKET;
    IPsecContext ipsecContext = { 0 };
    int exitCode = 0;
    unsigned short port = (unsigned short)_wtoi(DEFAULT_PORT_W);

    // Print banner
    PrintInfo(L"===========================================\n");
    PrintInfo(L"  WFP IPsec Server\n");
    PrintInfo(L"  Secure Network Communication Server\n");
    PrintInfo(L"===========================================\n\n");

    // Parse command line arguments
    if (argc > 1)
    {
        port = (unsigned short)_wtoi(argv[1]);
        if (port == 0)
        {
            PrintInfo(L"Invalid port number. Using default port 54321\n");
            port = (unsigned short)_wtoi(DEFAULT_PORT_W);
        }
    }

    PrintInfo(L"Server port: %u\n", port);

    // Check for admin privileges
    if (!IsRunningAsAdmin())
    {
        PrintInfo(L"\nWARNING: Server is not running with administrator privileges.\n");
        PrintInfo(L"IPsec configuration will not be available.\n");
        PrintInfo(L"For secure communication, please run as administrator.\n\n");
    }

    // Initialize Winsock
    if (!InitializeWinsock())
    {
        return 1;
    }

    // Initialize IPsec
    if (!InitializeIPsec(&ipsecContext, port, true))
    {
        PrintError(L"Failed to initialize IPsec");
        // Continue without IPsec
    }

    // Set up console handler for graceful shutdown
    SetConsoleCtrlHandler(ConsoleHandler, TRUE);

    // Create listening socket (dual-stack: IPv4 and IPv6)
    struct addrinfo hints = { 0 };
    struct addrinfo* result = NULL;

    hints.ai_family = AF_UNSPEC;  // Support both IPv4 and IPv6
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    char portStr[16];
    snprintf(portStr, sizeof(portStr), "%u", port);

    int iResult = getaddrinfo(NULL, portStr, &hints, &result);
    if (iResult != 0)
    {
        PrintInfo(L"getaddrinfo failed: %d\n", iResult);
        exitCode = 1;
        goto cleanup;
    }

    // Create socket
    listenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (listenSocket == INVALID_SOCKET)
    {
        PrintError(L"Failed to create socket");
        freeaddrinfo(result);
        exitCode = 1;
        goto cleanup;
    }

    // Bind socket
    iResult = bind(listenSocket, result->ai_addr, (int)result->ai_addrlen);
    freeaddrinfo(result);
    if (iResult == SOCKET_ERROR)
    {
        PrintError(L"Failed to bind socket");
        exitCode = 1;
        goto cleanup;
    }

    // Listen
    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        PrintError(L"Failed to listen on socket");
        exitCode = 1;
        goto cleanup;
    }

    PrintInfo(L"\nServer listening on port %u (IPv4 and IPv6)\n", port);
    PrintInfo(L"Waiting for client connections... (Press Ctrl+C to stop)\n\n");

    // Accept connections
    while (g_Running)
    {
        // Set socket to non-blocking for timeout
        u_long mode = 1;
        ioctlsocket(listenSocket, FIONBIO, &mode);

        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(listenSocket, &readSet);

        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        int selectResult = select(0, &readSet, NULL, NULL, &timeout);
        if (selectResult == SOCKET_ERROR)
        {
            PrintError(L"Select failed");
            break;
        }

        if (selectResult == 0)
        {
            // Timeout - check if we should continue
            continue;
        }

        // Accept client connection (supports both IPv4 and IPv6)
        struct sockaddr_storage clientAddr;
        int clientAddrLen = sizeof(clientAddr);
        clientSocket = accept(listenSocket, (struct sockaddr*)&clientAddr, &clientAddrLen);

        if (clientSocket == INVALID_SOCKET)
        {
            if (WSAGetLastError() != WSAEWOULDBLOCK)
            {
                PrintError(L"Failed to accept client connection");
            }
            continue;
        }

        // Set back to blocking mode
        mode = 0;
        ioctlsocket(clientSocket, FIONBIO, &mode);

        // Handle client (in this simple version, we handle one at a time)
        HandleClient(clientSocket);
    }

cleanup:
    if (listenSocket != INVALID_SOCKET)
    {
        closesocket(listenSocket);
    }

    CleanupIPsec(&ipsecContext);
    CleanupWinsock();

    PrintInfo(L"\nServer stopped.\n");
    return exitCode;
}
