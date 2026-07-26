#ifndef SHELL_H
#define SHELL_H


typedef struct {

    char **argv;

    char *input_file;

    char *output_file;

    int background;

} Command;


void shell_init();

void shell_loop();

void shell_destroy();


#endif
