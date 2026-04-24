#include "worker_ipc.h"

#include <stdio.h>
#include "../lib/shared.h"
#include "../lib/ipc.h"

void lock_worker_stats(int semid) {
    semaphore_op(semid, SEM_STATS_WORKER, -1);
}

void unlock_worker_stats(int semid) {
    semaphore_op(semid, SEM_STATS_WORKER, 1);
}


void notify_clock_in(int semid) {
    semaphore_op(semid, SEM_TIMB, 1);
}

void wait_for_day_start(int semid) {
    semaphore_op(semid, SEM_DAY_CHANGE, -1);
}

void notify_client_served(int semid, int client_index) {
    semaphore_op(semid, SEM_USER_BASE + client_index, 1);
}