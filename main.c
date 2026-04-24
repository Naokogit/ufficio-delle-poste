#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include "./lib/services.h"
#include "./lib/utils/path_utils.c"

/*
 * Punto di ingresso del programma.
 * In un sistema Unix, la funzione main viene eseguita come processo principale (PID iniziale).
 * Questo modulo ha il solo scopo di iniziare l'esecuzione del progetto avviando il processo "director".
 */

void print_project_banner() {
    printf(
        "\n  ▖▖▐▘▐▘▘  ▘     ▌  ▜ ▜     ▄▖    ▗     \n"
        "  ▌▌▜▘▜▘▌▛▘▌▛▌  ▛▌█▌▐ ▐ █▌  ▙▌▛▌▛▘▜▘█▌  \n"
        "  ▙▌▐ ▐ ▌▙▖▌▙▌  ▙▌▙▖▐▖▐▖▙▖  ▌ ▙▌▄▌▐▖▙▖  \n\n"
                                      
    );
}

void validate_arguments_or_exit(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <file-configurazione>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
}

void execute_director_or_exit(const char* director_path, const char* config_path) {
    execl(director_path, director_path, config_path, NULL);
    perror("[MAIN] Errore durante l'esecuzione di execl");
    exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]) {
    print_project_banner();
    char* exe_dir = get_executable_directory_or_exit();
    char director_path[1024];
    snprintf(director_path, sizeof(director_path), "%s/director", exe_dir);

    validate_arguments_or_exit(argc, argv);

    char* config_path = argv[1];
    execute_director_or_exit(director_path, config_path);
}