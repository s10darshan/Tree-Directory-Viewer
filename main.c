#include <stdio.h>

int main(int argc, char **argv){
    const char *path = "."; // default path is the current dir

    if (argc > 1){
        path = argv[1];
    }

    int err = walk(path);

    return err;
}