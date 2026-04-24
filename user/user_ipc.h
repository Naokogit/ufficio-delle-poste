#ifndef USER_IPC_H
#define USER_IPC_H

#include <stdio.h>
#include "../lib/shared.h"
#include "../lib/ipc.h"
#include "../lib/common/common_ipc.h"

int wait_for_new_day(int semid, SimState* state);

void wait_for_user_slot_response(int semid, int user_index);

int send_request(int msqid, RequestMsg* msg);

void lock_user_stats(int semid);
void unlock_user_stats(int semid);

#endif //USER_IPC_H
