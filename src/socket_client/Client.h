#ifndef Client_h
#define Client_h

#include <stdbool.h>
#include <stddef.h>

bool client_connect(const char* ip, int port);
bool client_send_text(const char* line);
bool client_receive_line(char* out, size_t out_size);
void client_disconnect(void);

#endif