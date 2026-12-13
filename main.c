#include <stdio.h>
#include <dirent.h>
#include <string.h>


void print_file(const char *name, int is_dir, int indent){

    if (indent)
        printf("%*c", indent*2, ' ');

    if(is_dir)
        printf("\033[0;34m%s\033[0m\n", name);
    else
        printf("%s", name);

}

int walk(const char *path, int indent){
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

        print_file(name, 1, 3);

        // walk to the subpaths

        size_t len = strlen(path) + strlen(name) + 2;
        char sub_path[len];

        snprintf(sub_path, len, "%s/%s", path, name);
        walk(sub_path, indent+1);

        print_file(name, 0, indent);
        
    }

    closedir(dir);
}

int main(){
    const char *path = "."; // default path is the current dir

    int err = walk(path, 0);

    return err;
}