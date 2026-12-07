#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

int main(void){
    char *line=NULL;
    size_t len=0;
    ssize_t nread;

    printf(">");
    fflush(stdout);
    while((nread= getline(&line,&len,stdin))!=-1){
        printf("%s", line);
        printf(">");
        fflush(stdout);
    }
    printf("\n");
    free(line);
    return 0;
}