#include <stdio.h>
#include "Client.h"

int main()
{
    char ip[50];

    printf("Enter Server IP: ");
    scanf("%49s", ip);

    if (client_connect(ip, 5000))
    {
        printf("Connected successfully!\n");
    }
    else
    {
        printf("Connection failed!\n");
        return 1;
    }

    client_disconnect();

    return 0;
}