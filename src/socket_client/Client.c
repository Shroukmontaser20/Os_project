#include "Client.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string.h>

#define BUFFER_SIZE 4096

static SOCKET clientSocket = INVALID_SOCKET;
static char buffer[BUFFER_SIZE];
static size_t bufferLength = 0;
static bool winsockInitialized = false;

// Connect to the server
bool client_connect(const char* ip, int port)
{
    if (ip == NULL || port <= 0 || port > 65535 ||
        clientSocket != INVALID_SOCKET)
        return false;

    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        return false;

    winsockInitialized = true;
    bufferLength = 0;

    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (clientSocket == INVALID_SOCKET)
    {
        client_disconnect();
        return false;
    }

    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons((u_short)port);

    if (inet_pton(AF_INET, ip, &serverAddress.sin_addr) != 1)
    {
        client_disconnect();
        return false;
    }

    if (connect(clientSocket,
        (struct sockaddr*)&serverAddress,
        sizeof(serverAddress)) == SOCKET_ERROR)
    {
        client_disconnect();
        return false;
    }

    return true;
}

// Send a message to the server
bool client_send_text(const char* line)
{
    if (clientSocket == INVALID_SOCKET || line == NULL)
        return false;

    size_t length = strlen(line);

    if (length >= BUFFER_SIZE - 1)
        return false;

    char message[BUFFER_SIZE];

    memcpy(message, line, length);
    message[length] = '\n';

    size_t totalSent = 0;

    while (totalSent < length + 1)
    {
        int sent = send(
            clientSocket,
            message + totalSent,
            (int)(length + 1 - totalSent),
            0
        );

        if (sent <= 0)
            return false;

        totalSent += (size_t)sent;
    }

    return true;
}

// Receive one complete line from the server
bool client_receive_line(char* out, size_t out_size)
{
    if (clientSocket == INVALID_SOCKET ||
        out == NULL || out_size == 0)
        return false;

    while (1)
    {
        for (size_t i = 0; i < bufferLength; i++)
        {
            if (buffer[i] == '\n')
            {
                size_t lineLength = i;

                if (lineLength >= out_size)
                    return false;

                memcpy(out, buffer, lineLength);
                out[lineLength] = '\0';

                memmove(
                    buffer,
                    buffer + i + 1,
                    bufferLength - i - 1
                );

                bufferLength -= i + 1;
                return true;
            }
        }

        if (bufferLength == BUFFER_SIZE)
            return false;

        int received = recv(
            clientSocket,
            buffer + bufferLength,
            (int)(BUFFER_SIZE - bufferLength),
            0
        );

        if (received <= 0)
            return false;

        bufferLength += (size_t)received;
    }
}

// Disconnect and release Winsock resources
void client_disconnect(void)
{
    if (clientSocket != INVALID_SOCKET)
    {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }

    if (winsockInitialized)
    {
        WSACleanup();
        winsockInitialized = false;
    }

    bufferLength = 0;
}