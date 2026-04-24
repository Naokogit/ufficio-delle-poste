#include "simulation_ipc.h"
#include <errno.h>
#include <stdio.h>

void signal_simulation_start(int semid, int total_expected) {
    semaphore_op(semid, SEM_SIM_START, total_expected);
}

void wait_for_end_of_day(int semid, int total_expected) {
    semaphore_op(semid, SEM_DAY_END, -total_expected);
}

void notify_end_of_day_to_all(int semid, int total_expected) {
    semaphore_op(semid, SEM_DAY_ENDING, total_expected);
}

void notify_new_day(int semid, int total_expected) {
    semaphore_op(semid, SEM_DAY_CHANGE, total_expected);
}

void release_waiting_processes(int semid, int total_expected, Config* config) {
    semaphore_op(semid, SEM_TIMB, total_expected);
    semaphore_op(semid, SEM_DAY_END, total_expected);
    for (int i = 0; i < config->nof_users + config->nof_extra_users; i++) {
        semaphore_op(semid, SEM_USER_BASE + i, total_expected);
    }
}

void notify_users_in_attesa(int semid, Config* config, SimState* state) {
    int total_users = config->nof_users + state->users_aggiunti;

    for (int i = 0; i < total_users; i++) {
        state->risultato_richiesta[i] = -1;
        semaphore_op(semid, SEM_USER_BASE + i, 1);
    }
}

void reset_day_ending_semaphore(int semid) {
    set_semaphore(semid, SEM_DAY_ENDING, 0);
}

void reset_timbri_semaphore(int semid) {
    set_semaphore(semid, SEM_TIMB, 0);
}

void reset_semaphores_for_new_day(int semid) {
    reset_day_ending_semaphore(semid);
    reset_timbri_semaphore(semid);
}

void clear_request_queue() {
    int msqid = msgget(REQUEST_MSG_KEY, 0666);
    if (msqid == -1) return;

    RequestMsg msg;
    while (1) {
        ssize_t res = msgrcv(msqid, &msg, sizeof(RequestMsg) - sizeof(long), 0, IPC_NOWAIT);
        if (res == -1) {
            if (errno != ENOMSG) {
                perror("[DIRETTORE] Errore svuotamento MQ");
            }
            break;
        }
    }
}