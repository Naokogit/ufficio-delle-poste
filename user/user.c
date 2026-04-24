#include "user.h"

int main(int argc, char* argv[]) {
    srand(time(NULL) ^ getpid());
    signal(SIGTERM, handle_sigterm);

    int shmid = get_or_create_shared_memory(SHM_KEY, sizeof(SimState), 0666);
    SimState* state = attach_shared_memory(shmid);

    int semid = get_or_create_semaphore_set(REQUEST_SEM_KEY, 0, 0666);

    int req_msqid = get_message_queue(0666);

    Config config = state->config;
    state_global = state; // salva puntatore globale per handler SIGTERM
    
    int user_index = register_user_in_stats(semid, state, &config);

    // Notifica al processo direttore (controller) che l'utente è pronto
    if(notify_ready(semid) == -1) {
        perror("[USER] Errore semop notify_ready");
        if (shmdt(state) == -1) perror("[ERROR] shmdt fallita dopo notify_ready");
        exit(EXIT_FAILURE);
    }

    wait_for_simulation_start(semid);

    user_simulation_loop(state, &config, user_index, semid, req_msqid);
    return 0;
}