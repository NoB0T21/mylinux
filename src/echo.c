#include <stdio.h>
#include <string.h>

void command_echo(int argc, char *argv[]){
    printf("%d\n", argc);
    printf("Words: ");
    for (int i = 1; i <= argc; i++) {
        printf("%s ", argv[i]);
        printf("%d\n", i);

    }
    printf("\n");
}