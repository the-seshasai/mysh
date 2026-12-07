#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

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

        if (args[0] == NULL) {
            continue;
        }

        // built-ins
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        if (strcmp(args[0], "cd") == 0) {
            char *dir = args[1];
            if (dir == NULL) {
                dir = getenv("HOME");
                if (dir == NULL) {
                    fprintf(stderr, "cd: HOME not set\n");
                    continue;
                }
            }
            if (chdir(dir) == -1) {
                perror("cd");
            }
            continue;
        }

        if (strcmp(args[0], "help") == 0) {
            printf("mysh built-ins:\n");
            printf("  cd [dir]  change directory (no argument goes home)\n");
            printf("  help      show this message\n");
            printf("  exit      quit the shell\n");
            continue;
        }

        // external commands
        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror(args[0]);
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            waitpid(pid, NULL, 0);
        } else {
            perror("fork");
        }
    }

    printf("\n");
    free(line);
    return 0;
}