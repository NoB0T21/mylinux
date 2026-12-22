#include <stdio.h>
#include <string.h>

void print_echo_e(const char *s) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] == '\\' && s[i + 1] != '\0') {
            i++;
            switch (s[i]) {
                case 'n':  putchar('\n'); break;
                case 't':  putchar('\t'); break;
                case 'r':  putchar('\r'); break;
                case 'b':  putchar('\b'); break;
                case 'a':  putchar('\a'); break;
                case 'f':  putchar('\f'); break;
                case 'v':  putchar('\v'); break;
                case '\\': putchar('\\'); break;
                default:
                    putchar('\\');
                    putchar(s[i]);
                    break;
            }
        } else {
            putchar(s[i]);
        }
    }
    putchar('\n');
    return;
}

void command_echo(int argc, char *argv[]){
    int i = 1;
    int newline = 1;
    if(strcmp(argv[1],"-n")==0){
        i=2;
        newline = 0;
        printf("\033[32m");
    } else if (strcmp(argv[1],"-e")==0) {
        i=2;
        newline = 2;
    }
    int first = i;
    for (; i < argc; i++) {
        if(i>first)putchar(' ');
        
        if(newline==2) print_echo_e(argv[i]);
        else fputs(argv[i], stdout);
        printf("\033[0m");
    }
    if (newline) {
        putchar('\n');
    }
}