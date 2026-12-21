#include <stdio.h>
#include <string.h>
#include "../include/commands.h"

int main(int argc, char *argv[]) {
    if(argc<2){
        printf("Usage: mylinux <command> [arguments]\n");
        return 1;
    }

    if(strcmp(argv[1], "echo") == 0) {
        command_echo(argc-1, argv+1 );
    }
    else{
        printf("Unknown command %s\n", argv[1]);
        return 1;
    }

    return 0;
}