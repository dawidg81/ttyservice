#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

typedef struct {const char* name; char* content;} help_document;

help_document help_documents[] = {
  {
    "terminal",
"\
 = About The Terminal =\n\n\
A terminal is a program/device that displays text in cells.\n\
The classic ones support 16 colors: 8 dim and 8 bright. The modern ones support\n\
256 colors. A standard terminal is 80 cells wide and 24 cells high.\n\n\
\x1b[30;47mBlack \x1b[90mBright Black\n\
\x1b[0m\x1b[31mRed \x1b[91mBright Red\n\
\x1b[0m\x1b[32mGreen \x1b[92mBright Green\n\
\x1b[0m\x1b[33mYellow \x1b[93mBright Yellow\n\
\x1b[0m\x1b[34mBlue \x1b[94mBright Blue\n\
\x1b[0m\x1b[35mMagenta \x1b[95mBright Magenta\n\
\x1b[0m\x1b[36mCyan \x1b[96mBright Cyan\n\
\x1b[0m\x1b[37mWhite \x1b[97mBright White\n\
\x1b[0m\
"
  }

};

/* TODO: implement pager.
An user-friendly pager tool to display the hardcoded documents.
*/
void pager(help_document doc) {
    /* Display lines
     * Lines count starting at 0.
     * Show max 23 lines of the documents. 
     * The 24th line is used for guide text. */
    int current_line = 0; /* Line shown at the beginning, the first line */
    const int MAX_LINES = 23;
    char* guide_text = "Use <UP> and <DOWN> arrow keys to scroll";

    char* p = doc.content;
    /* strchr()
    Pointer to first newline appearance
    in doc.content */
    char* lstart = p;
    char* lend = strchr(p, '\n');

    printf("\x1b[2J");

    while (lend != NULL) {
        printf("%.*s", lend - lstart + 1, lstart);
        if (lend != NULL) lstart = lend+1;
        else { printf("%.*s", lend - strlen(doc.content), lstart); } /*FIXME*/
        /* char* l = lstart; */
        lend = strchr(lend+1, '\n');
    }
}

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
            if (args[1] != NULL) if (strcmp(args[1], "terminal") == 0)
                pager(help_documents[0]);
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
