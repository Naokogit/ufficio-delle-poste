#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "path_utils.h"

char* get_executable_directory() {
    static char path[1024];
    size_t count = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if (count != -1) {
        path[count] = '\0';
        char* last_slash = strrchr(path, '/');
        if (last_slash) {
            *last_slash = '\0';
        }
        return path;
    } else {
        perror("readlink");
        return NULL;
    }
}

char* get_executable_directory_or_exit() {
    char* dir = get_executable_directory();
    if (dir == NULL) {
        fprintf(stderr, "[PATH_UTILS] Impossibile ottenere la directory dell'eseguibile.\n");
        exit(EXIT_FAILURE);
    }
    return dir;
}