#include "supplier_ipc.h"

void wait_for_workers_clockin(int semid, int total_expected) {
    semaphore_op(semid, SEM_TIMB, -total_expected);
}

void notify_request_failure(SimState* state, int semid, int user_index) {
    state->risultato_richiesta[user_index] = -1;
    semaphore_op(semid, SEM_USER_BASE + user_index, 1);
}