#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARGS 64
#define DELIMS " \t\n"

int main(void) {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    char *args[MAX_ARGS];

    while (1) {
        printf("> ");
        fflush(stdout);

        nread = getline(&line, &len, stdin);
        if (nread == -1) {
            break;
        }

        int argc = 0;
        char *token = strtok(line, DELIMS);
        while (token != NULL && argc < MAX_ARGS - 1) {
            args[argc++] = token;
            token = strtok(NULL, DELIMS);
        }
        args[argc] = NULL;

        for (int i = 0; args[i] != NULL; i++) {
            printf("%s\n", args[i]);
        }
    }

    printf("\n");
    free(line);
    return 0;
}