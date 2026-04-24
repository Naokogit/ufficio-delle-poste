#ifndef SUPPLIER_IPC_H
#define SUPPLIER_IPC_H


#include <stdio.h>
#include "../lib/shared.h"
#include "../lib/ipc.h"
#include "../lib/common/common_ipc.h"

void wait_for_workers_clockin(int semid, int total_expected);
void notify_request_failure(SimState* state, int semid, int user_index);
#endif //USER_SIMULATION_H