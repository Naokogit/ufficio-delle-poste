#include "supplier_simulation.h"

SimState* state_global = NULL;

void handle_sigterm(int signum) {
    if (state_global != NULL) shmdt(state_global);
    exit(0);
}

void supplier_simulation_loop(SimState* state, const Config* config, int semid, int msqid) {

    int total_expected = config->nof_workers;
    int day = 1;

    while (state->sim_running) {

        day = wait_for_new_day(semid, state);
        if (day > config->sim_duration) break;

        wait_for_workers_clockin(semid, total_expected);

        process_requests_for_day(state, config, semid, msqid);

        wait_and_notify_end_of_day(semid);
    }
}


void process_requests_for_day(SimState* state, const Config* config, int semid, int msqid) {

    while (!state->day_ending && state->sim_running) {

        RequestMsg msg;
        ssize_t result = msgrcv(msqid, &msg, sizeof(RequestMsg) - sizeof(long), 0, IPC_NOWAIT);

        if (result == -1) {
            if (errno == ENOMSG) {
                struct timespec ts = {0, 10000000}; // 10ms
                nanosleep(&ts, NULL);
                continue;
            } else {
                perror("[SUPPLIER] Errore msgrcv");
                break;
            }
        }

        handle_single_request(state, config, semid, msqid, &msg);
    }
}

int find_user_index(SimState* state, const Config* config, pid_t pid_user) {
    for (int i = 0; i < config->nof_users + config->nof_extra_users; i++) {
        if (state->user_stats[i].pid == pid_user) {
            return i;
        }
    }
    return -1;
}

bool is_service_available_and_erogable(SimState* state, const Config* config, int servizio_id) {
    bool service_available = false;
    bool service_erogable = false;

    for (int i = 0; i < config->nof_workers_seats; i++) {
        if (state->sportelli[i].servizio_id == servizio_id) {
            service_available = true;
            if (state->sportelli[i].occupato != -1) {
                service_erogable = true;
            }
        }
    }
    return service_available && service_erogable;
}

bool assign_user_to_sportello(SimState* state, const Config* config, RequestMsg* msg, int user_index) {
    for (int i = 0; i < config->nof_workers_seats && state->sim_running; i++) {
        Sportello* sportello = &state->sportelli[i];
        if (is_sportello_compatible(&state->sportelli[i], msg->servizio_id) &&
            is_sportello_available(&state->sportelli[i])) {

            state->sportelli[i].cliente_pid = msg->pid_user;
            state->sportelli[i].cliente_servizio_id = msg->servizio_id;
            state->sportelli[i].cliente_orario = msg->orario_minuto;
            state->sportelli[i].cliente_index = user_index;
            return true;
        }
    }
    return false;
}

void handle_single_request(SimState* state, const Config* config, int semid, int msqid, RequestMsg* msg) {
    
    int user_index = find_user_index(state, config, msg->pid_user);
    
    if (!is_service_available_and_erogable(state, config, msg->servizio_id)) {
        if (user_index != -1) {
            notify_request_failure(state, semid, user_index);
        }
        return;
    }

    if (!assign_user_to_sportello(state, config, msg, user_index)) {
        msg->mtype = REQUEST_MTYPE;
        if (msgsnd(msqid, msg, sizeof(RequestMsg) - sizeof(long), 0) == -1) {
            perror("[SUPPLIER] Errore reinserimento messaggio in coda");
        }
    }
}
