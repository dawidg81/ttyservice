#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

typedef struct {const char* name; const char* content} help_document;

void shell(void) {
    char input[MAX_INPUT];

    printf("\x1b[93mHello, Guest! \x1b[33mThis is a terminal.\nIt works like a "
            "teletypewriter (\"tty.\") - You type and receive text.\nType "
            "\x1b[3;94m\"help\"\x1b[23;33m and press "
            "\x1b[3;94m<Enter>\x1b[23;33m to get started.\n\x1b[0m");

    while (1) {
        char *args[MAX_ARGS];
        int argc = 0;

        printf("\x1b[97m>\x1b[0m ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) break;

        input[strcspn(input, "\n")] = '\0';
        char *token = strtok(input, " \t");

        while (token != NULL && argc < MAX_ARGS - 1) {
            args[argc++] = token;
            token = strtok(NULL, " \t");
        }

        args[argc] = NULL;

        if (argc == 0) {
            continue;
        }

        char *cmd = args[0];

        if (strcmp(cmd, "help") == 0) {
            printf("Type:\nhelp terminal - for information on terminal\n"
                    "help commands - information for available commands\n");
        }
        else if (strcmp(cmd, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }
        else {
            printf("\x1b[91mUnknown command!\x1b[0m See help\n", cmd);
        }
    }
}

int main(void) {
    shell();
    return 0;
}
