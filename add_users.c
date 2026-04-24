#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>

#include "../lib/shared.h"
#include "../lib/ipc.h"
#include "../lib/utils/path_utils.h"

int find_free_user_slot(SimState* state, const Config* config);
bool can_add_extra_user(SimState* state, const Config* config);
void launch_new_user_process(const char* exe_dir, int user_index);
void increment_extra_user_counter(SimState* state);

int main(int argc, char* argv[]) {

    char* exe_dir = get_executable_directory_or_exit();

    int shmid = get_or_create_shared_memory(SHM_KEY, sizeof(SimState), 0666);
    SimState* state = attach_shared_memory(shmid);

    Config config = state->config;

    int user_index = find_free_user_slot(state, &config);
    if (user_index == -1) {
        fprintf(stderr, "[ADD_USER] Nessuno slot disponibile per nuovi utenti.\n");
        shmdt(state);
        return EXIT_FAILURE;
    }

    if (can_add_extra_user(state, &config)) {
        launch_new_user_process(exe_dir, user_index);
        state->users_aggiunti++;
    } else {
        printf("[ADD_USER] Limite massimo utenti extra già raggiunto.\n");
    }

    shmdt(state);
    return EXIT_SUCCESS;
}

int find_free_user_slot(SimState* state, const Config* config) {
    for (int i = 0; i < config->nof_users + config->nof_extra_users; i++) {
        if (state->user_stats[i].pid == 0) {
            return i;
        }
    }
    return -1;
}

bool can_add_extra_user(SimState* state, const Config* config) {
    return state->users_aggiunti < config->nof_extra_users;
}

void launch_new_user_process(const char* exe_dir, int user_index) {
    char user_path[1024];
    snprintf(user_path, sizeof(user_path), "%s/user", exe_dir);

    char index_arg[16];
    snprintf(index_arg, sizeof(index_arg), "%d", user_index);

    pid_t pid = fork();
    if (pid == -1) {
        perror("[ADD_USER] Errore fork");
        return;
    } else if (pid == 0) {
        execl(user_path, user_path, index_arg, NULL);
        perror("[ADD_USER] Errore exec user");
        exit(EXIT_FAILURE);
    }

    printf("[ADD_USER] Aggiunto user con PID %d (slot %d)\n", pid, user_index);
    fflush(stdout);
}