#include "common_ipc.h"

void wait_for_simulation_start(int semid) {
    semaphore_op(semid, SEM_SIM_START, -1);
}

void wait_and_notify_end_of_day(int semid) {
    wait_for_end_of_day(semid);
    notify_day_ended(semid);
}

void wait_for_end_of_day(int semid) {
    semaphore_op(semid, SEM_DAY_ENDING, -1);
}

void notify_day_ended(int semid) {
    semaphore_op(semid, SEM_DAY_END, 1);
}

int wait_for_new_day(int semid, SimState* state) {
    semaphore_op(semid, SEM_DAY_CHANGE, -1);
    return state->day;
}