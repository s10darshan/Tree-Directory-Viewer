#include <stdio.h>
#include <string.h>

/* C POSIX library that contains constructs that facilitate dir traversing */ 
#include <dirent.h> 

/* print the name of the file and dir with indents */
void print_file(const char *name, int is_dir, int indent){

    if (indent)
        printf("%*c", indent*2, ' ');

    if(is_dir)
        printf("\033[0;34m%s\033[0m\n", name);
    else
        printf("%s", name);

}

/* traverse the dir and sub-dir through recursion */
int walk(const char *path, int indent){
    /* opening the dir */
    DIR *dir = opendir(path); // DIR: a type representing a dir stream

    /* Input validation */
    if (!dir){
        perror("opendir");
        return 1;
    }

    struct dirent *dp;

    /* reading the dir until we read NULL/EOF */
    while((dp = readdir(dir)) != NULL){
        const char *name = dp->d_name;
        printf("%s\n", name);

        // ignore files
        if (strcmp(name, ".") || strcmp(name, ".."))
            continue;

        // if (dp->d_type)
        print_file(name, 1, 3);

        // walk to the subpaths

        size_t len = strlen(path) + strlen(name) + 2;
        char sub_path[len];

        snprintf(sub_path, len, "%s/%s", path, name);
        walk(sub_path, indent+1);

        print_file(name, 0, indent);
        
    }

    /* closing the dir */
    closedir(dir);
}

int main(){
    const char *path = "."; // default path is the current dir

    int err = walk(path, 0);

    return err;
}