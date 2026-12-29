#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

typedef struct {const char* name; const char* content;} help_document;

help_document help_documents[] = {
  {
    "terminal",
"\
 = About The Terminal =\n\
A terminal is a program/device that displays text in cells.\n\
The classic ones support 16 colors: 8 dim and 8 bright. The modern ones support\n\
256 colors. A standard terminal is 80 cells wide and 24 cells high.\n\
\x1b[30;47mBlack \x1b[90mBright Black\n\
\x1b[0m\x1b[31mRed \x1b[91mBright Red\n\
\x1b[0m\x1b[32mGreen \x1b[92mBright Green\n\
\x1b[0m\x1b[33mYellow \x1b[93mBright Yellow\n\
\x1b[0m\x1b[34mBlue \x1b[94mBright Blue\n\
\x1b[0m\x1b[35mMagenta \x1b[95mBright Magenta\n\
\x1b[0m\x1b[36mCyan \x1b[96mBright Cyan\n\
\x1b[0m\x1b[37mWhite \x1b[97mBright White\n\
\x1b[0m\n\
"
  }

};

/* TODO: implement pager.
An user-friendly pager tool to display the hardcoded documents.
*/

#define PAGER_MAX_LINES 23
#define PAGER_MAX_TOTAL 256

int pager(help_document doc) {
    /* Display lines
     * Lines count starting at 0.
     * Show max 23 lines of the documents. 
     * The 24th line is used for guide text. */
    int current_line = 0; /* Line shown at the beginning, the first line */
    char* guide_text =
"\
Press <UP> and <DOWN> arrow keys to scroll, <Q> to exit\
";

    /* FIXME: `strtok()` destroys `doc`! */
    /* char *line = strtok(doc, "\n"); */

    /*
    char* lines[] = splitted document into lines by newline
    char * strchr( const char * str, int z );
    */

    const char* lines[PAGER_MAX_TOTAL];

    int count = 0;
    const char* p = doc.content;
    while(count < PAGER_MAX_LINES) {
        lines[count++] = p;
        const char* nl = strchr(p, '\n');
        if (nl == NULL) break;
        p = nl + 1;
    }

    int total = count;
    int top = 0;

    for (;;) {
        printf("\x1b[2J\x1b[H");
        for (int i=top; i < top + PAGER_MAX_LINES && i < total; i++)
            printf("%s\n", lines[i]);

        printf("\x1b[7m %s \x1b[0m", guide_text);
        fflush(stdout);

        int c = getchar();
        if (c == 'q') break;
        if (c == 27 && getchar() == '[') {
            c = getchar();
            if (c == 'A' && top > 0) top--;
            if (c == 'B' && top + VIEW_LINES < total) top++;
        }
    }

    return 0;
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
            if (strcmp(args[1], "terminal") == 0) pager(help_documents[0]);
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
