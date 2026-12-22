#include <stdio.h>
#include <string.h>
#include "../include/commands.h"

int main(int argc, const char *argv[]) {
    if(argc<2){
        printf("\033[33mUsage: mylinux <command> [arguments]\033[0m\n");
        return 1;
    }

    if(strcmp(argv[1], "echo") == 0) {
        command_echo(argc-1, argv+1 );
    }
    if(strcmp(argv[1], "cat") == 0) {
        command_cat(argc-1, argv+1 );
    }
    else{
        printf("\033[31mUnknown command %s\033[0m\n", argv[1]);
        return 1;
    }

    return 0;
}