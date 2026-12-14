#include <stdio.h>
#include <string.h>

/* data returned by the stat() */
#include <sys/stat.h>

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
    DIR *dir = opendir(path); // DIR: a struct representing a dir stream, not defined in POSIX

    /* Input validation */
    if (!dir){
        perror("opendir");
        return -1;
    }

    struct dirent *dp; // contains info about dir

    /* reading the dir until we read NULL/EOF */
    while((dp = readdir(dir)) != NULL){
        const char *name = dp->d_name; // name of the entry——files or sub-dir

        /* ignore the special current and parent directory entries */
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
            continue;

        // +2 accounts for for \0 and the '/' between the strings
        size_t len = strlen(path) + strlen(name) + 2; 
        char sub_path[len];

        /*  ---snprintf(char *s, size_t n, const char *format)---

            same as `printf()`, but stores the 'format'-ed text into the 
            memory(buffer) pointed to by `s`; `n` is the max no. of bytes
            to be used in the buffer.
        */
        snprintf(sub_path, len, "%s/%s", path, name);

        
        struct stat st;// info about returned is stored in st

        /*  S_ISDIR(m) checks if file type stored in `m` is a dir 
            '1' if dir, else '0'
        */
        if (stat(sub_path, &st) == 0 && S_ISDIR(st.st_mode)){
            /* middle argument determines file or dir; '1' for dir, else '0' */
            print_file(name, 1, indent);

            // walk to the subpaths
            walk(sub_path, indent+1);
        } else {
            print_file(name, 0, indent);
        }
    }

    /* closing the dir */
    closedir(dir);
}

int main(){
    const char *path = "."; // default path is the current dir

    int err = walk(path, 0);

    return err;
}