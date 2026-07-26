#include "shell.h"
#include <stdbool.h>
#include <fcntl.h>

static bool quit(){
    //TODO:to add the quit signal in the future
}
int main(int argc,char** argv)
{
    while(!quit()){
        shell_init();


        shell_loop();

    }
    shell_destroy();
    return 0;
}
