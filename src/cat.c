#define VERSION "1.0.0"

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<errno.h>

typedef struct {
    int number_all;
    int blank_number;
    int squeeze_blank;
} catOptions;

typedef struct {
    unsigned long line_number;
    int line_start;
    int previous_blank;
    int line_has_content;
} catState;

static void print_line_number(catState *state){
    printf("\033[35m%ld\033[0m\t", ++state->line_number);
}

static void output_character(
    unsigned char c,
    const catOptions *options
){
    putc(c, stdout);
}

static int process_stream(
    FILE *fd,
    const catOptions *options,
    catState *state
){
    int ch;
    while((ch = fgetc(fd)) != EOF){
        unsigned char c = (unsigned char)ch;

        if(
            state->line_start &&
            c=='\n' &&
            options->squeeze_blank&&
            state->previous_blank
        ) continue;

        if(state->line_start){
            if(options->number_all || (options->blank_number && c!='\n')) print_line_number(state);
            state->line_start = 0;
            state->line_has_content =  0;
        }
        if(c=='\n'){
            putchar('\n');

            state->previous_blank = !state->line_has_content;
            state->line_has_content = 0;
            state->line_start = 1;
        }else{
            output_character(c, options);
            state->line_has_content = 1;
        }
    }

    if(ferror(stdout)){
        return  -1;
    }

    return 0;
}

static int process_file(
    const char *filename,
    const catOptions *options,
    const catState *state
){
    FILE *fd;

    if(strcmp(filename, "-")==0) fd = stdin;
    else{
        fd = fopen(filename, "r");

        if(fd == NULL){
            fprintf(stderr, "mycat: %s: %s\n",
                    filename, strerror(errno));
            return 1;
        }
    }

    int result = process_stream(fd, options, state);

    if (fd != stdin) {
        if (fclose(fd) == EOF) {
            fprintf(stderr, "mycat: %s: close failed\n",
                    filename);
            result = -1;
        }
    }

    if (result != 0) {
        if (result == -1) {
            fprintf(stderr, "mycat: read/write error: %s\n",
                    filename);
        }
        return 1;
    }

    return 0;
}

void command_cat(int argc,const char *argv[]){
    catOptions options = {0};

    catState state = {
        .line_number=0,
        .line_start = 1,
        .previous_blank = 0,
        .line_has_content = 0
    };
    int i = 1;
    int j = 1;
    for (; i<argc; i++){
        if (argc>2 && strcmp(argv[i],"-n")==0 && options.number_all == 0){
            options.number_all = 1;
            j++;
        }else if (argc>2 && strcmp(argv[i],"-s")==0 && options.squeeze_blank == 0){
            options.squeeze_blank = 1;
            j++;
        }else if (argc>2 && strcmp(argv[i],"-d")==0 && options.blank_number == 0){
            options.blank_number = 1;
            j++;
        }else {
            break;
        }
    }
    int status = 0;
    
    if(argc <= 1){
        process_file("-", &options, &state);
    }else{
        for(; j<argc; j++){
            if(process_file(argv[j], &options, &state) != 0) status = 1;
        }
    }

    if (fflush(stdout) == EOF) {
        perror("mycat: stdout");
        status = 1;
    }

    exit(-1);
}