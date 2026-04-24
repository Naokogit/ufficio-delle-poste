#include "supplier.h"

int main(int argc, char* argv[]) {

    signal(SIGTERM, handle_sigterm);

    int shmid = get_or_create_shared_memory(SHM_KEY, sizeof(SimState), 0666);
    SimState* state = attach_shared_memory(shmid);

    int semid = get_or_create_semaphore_set(REQUEST_SEM_KEY, 0, 0666);
    int req_msqid = get_message_queue(0666);
    Config config = state->config;
    
    state_global = state;

    if (notify_ready(semid) == -1) {
        perror("[ERROR] notify_ready");
        if (shmdt(state) == -1) perror("[ERROR] shmdt dopo notify_ready");
        exit(EXIT_FAILURE);
    }

    wait_for_simulation_start(semid);
    
    supplier_simulation_loop(state, &config, semid, req_msqid);

    if (shmdt(state) == -1) {
        perror("[SUPPLIER] Errore shmdt");
    }

    return 0;
}
