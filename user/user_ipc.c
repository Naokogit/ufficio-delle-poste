#include "user_ipc.h"


int send_request(int msqid, RequestMsg* msg) {
    if (msgsnd(msqid, msg, sizeof(RequestMsg) - sizeof(long), 0) == -1) {
        perror("[USER] Errore invio messaggio");
        return -1;
    }
    return 0;
}

void wait_for_user_slot_response(int semid, int user_index) {
    semaphore_op(semid, SEM_USER_BASE + user_index, -1);
}

void lock_user_stats(int semid) {
    semaphore_op(semid, SEM_STATS_USER, -1);
}

void unlock_user_stats(int semid) {
    semaphore_op(semid, SEM_STATS_USER, 1);
}
