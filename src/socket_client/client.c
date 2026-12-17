#include "Client.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string.h>

// Socket الخاص بالـ Client
static SOCKET clientSocket = INVALID_SOCKET;

// Buffer لتجميع الرسائل المستقبلة
static char buffer[4096];
static size_t bufferLength = 0;

// حالة تشغيل Winsock
static bool winsockInitialized = false;

// الجزء الأول: الاتصال بالسيرفر
bool client_connect(const char* ip, int port)
{
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        return false;

    winsockInitialized = true;

    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (clientSocket == INVALID_SOCKET) {
        client_disconnect();
        return false;
    }

    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons((u_short)port);

    if (inet_pton(AF_INET, ip, &serverAddress.sin_addr) != 1) {
        client_disconnect();
        return false;
    }

    if (connect(clientSocket,
        (struct sockaddr*)&serverAddress,
        sizeof(serverAddress)) == SOCKET_ERROR) {
        client_disconnect();
        return false;
    }

    return true;
}

// الجزء الثاني: إرسال رسالة للسيرفر
bool client_send_text(const char* line)
{
    if (clientSocket == INVALID_SOCKET || line == NULL)
        return false;

    size_t length = strlen(line);
    char message[4096];

    if (length + 1 >= sizeof(message))
        return false;

    memcpy(message, line, length);
    message[length] = '\n';

    size_t totalSent = 0;

    while (totalSent < length + 1) {
        int sent = send(clientSocket,
            message + totalSent,
            (int)(length + 1 - totalSent), 0);

        if (sent <= 0)
            return false;

        totalSent += (size_t)sent;
    }

    return true;
}

// الجزء الثالث: استقبال سطر كامل من السيرفر
bool client_receive_line(char* out, size_t out_size)
{
    if (clientSocket == INVALID_SOCKET || out == NULL || out_size == 0)
        return false;

    while (1) {
        for (size_t i = 0; i < bufferLength; i++) {
            if (buffer[i] == '\n') {
                size_t lineLength = i;

                if (lineLength >= out_size)
                    return false;

                memcpy(out, buffer, lineLength);
                out[lineLength] = '\0';

                memmove(buffer, buffer + i + 1,
                    bufferLength - i - 1);

                bufferLength -= i + 1;
                return true;
            }
        }

        if (bufferLength == sizeof(buffer))
            return false;

        int received = recv(clientSocket,
            buffer + bufferLength,
            (int)(sizeof(buffer) - bufferLength), 0);

        if (received <= 0)
            return false;

        bufferLength += (size_t)received;
    }
}

// الجزء الرابع: قطع الاتصال
void client_disconnect(void)
{
    if (clientSocket != INVALID_SOCKET) {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }

    if (winsockInitialized) {
        WSACleanup();
        winsockInitialized = false;
    }

    bufferLength = 0;
}