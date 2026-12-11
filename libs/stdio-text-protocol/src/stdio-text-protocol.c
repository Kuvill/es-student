#include "stdio-text-protocol/stdio-text-protocol.h"
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
static char buffer[64];
static unsigned length;
static bool overflow;
static command_t command;
void stdio_text_protocol_init(void) { length = 0; overflow = false; }
const command_t *stdio_text_protocol_handle(void)
{
    int ch = getchar_timeout_us(0);
    if (ch == PICO_ERROR_TIMEOUT) return NULL;
    if (ch == '\b' || ch == 127) {
        if (length) { --length; overflow = false; printf("\b \b"); }
        return NULL;
    }
    if (ch == '\r' || ch == '\n') {
        if (!length && !overflow) return NULL;
        buffer[length] = '\0'; length = 0;
        printf("\n");
        memset(&command, 0, sizeof(command));
        command.truncated = overflow; overflow = false;
        char *word = strtok(buffer, " ");
        if (!word && !command.truncated) return NULL;
        command.name = word;
        while ((word = strtok(NULL, " ")) != NULL) {
            if (command.argc == COMMAND_MAX_ARGS) { command.truncated = true; break; }
            command.argv[command.argc++] = word;
        }
        return &command;
    }
    if (ch >= 0x20 && ch <= 0x7e) {
        if (length < sizeof(buffer) - 1) { buffer[length++] = (char)ch; putchar(ch); }
        else overflow = true;
    }
    return NULL;
}

