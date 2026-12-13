#include <stdio.h>
#include <dirent.h>
#include <string.h>


void print_file(const char *name, int is_dir){

    if(is_dir)
        printf("\033[0;34m%s\033[0m\n", name);
    else
        printf("%s", name);

}

int walk(const char *path){
    DIR *dir = opendir(path);
    if (!dir){
        perror("opendir");
        return 1;
    }

    struct dirent *dp;
    while((dp = readdir(dir)) != NULL){
        const char *name = dp->d_name;
        printf("%s\n", name);

        // ignore files
        if (strcmp(name, ".") || strcmp(name, ".."))
            continue;

    }

    closedir(dir);
}

int main(int argc, char **argv){
    const char *path = "."; // default path is the current dir

    if (argc > 1){
        path = argv[1];
    }

    int err = walk(path);

    return err;
}