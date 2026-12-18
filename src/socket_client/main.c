#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "client.h"

static volatile int g_running = 1;

static DWORD WINAPI recv_thread(LPVOID param)
{
    (void)param;
    char received[4096];

    while (g_running) {
        if (client_receive_line(received, sizeof(received))) {
            printf("\nReceived: %s\n", received);
            printf("Enter message (type exit to quit): ");
            fflush(stdout);
        } else {
            if (g_running) {
                printf("\nConnection closed or receive failed!\n");
                fflush(stdout);
            }
            break;
        }
    }
    return 0;
}

int main(void)
{
    char ip[50];
    char message[4096];

    printf("Enter Server IP: ");
    if (scanf("%49s", ip) != 1)
        return 1;

    if (!client_connect(ip, 5000)) {
        printf("Connection failed!\n");
        return 1;
    }

    printf("Connected successfully!\n");
    getchar(); /* consume leftover '\n' from scanf */

    HANDLE hRecv = CreateThread(NULL, 0, recv_thread, NULL, 0, NULL);
    if (!hRecv) {
        printf("Failed to create receive thread!\n");
        client_disconnect();
        return 1;
    }

    while (1) {
        printf("Enter message (type exit to quit): ");
        fflush(stdout);

        if (fgets(message, sizeof(message), stdin) == NULL)
            break;

        message[strcspn(message, "\r\n")] = '\0';

        if (strcmp(message, "exit") == 0)
            break;

        if (!client_send_text(message)) {
            printf("Failed to send message!\n");
            break;
        }
    }

    g_running = 0;
    client_disconnect();
    WaitForSingleObject(hRecv, 2000);
    CloseHandle(hRecv);

    printf("Disconnected.\n");
    return 0;
}