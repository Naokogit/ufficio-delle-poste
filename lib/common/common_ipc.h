#ifndef COMMON_IPC_H
#define COMMON_IPC_H

#include <stdio.h>
#include "../lib/shared.h"
#include "../lib/ipc.h"
#include "../lib/common/common_ipc.h"

void wait_for_simulation_start(int semid);

void wait_and_notify_end_of_day(int semid);
void wait_for_end_of_day(int semid);
void notify_day_ended(int semid);
int wait_for_new_day(int semid, SimState* state);
#endif //COMMON_IPC_H