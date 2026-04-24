#ifndef WORKER_IPC_H
#define WORKER_IPC_H

#include <stdio.h>
#include "../lib/shared.h"
#include "../lib/ipc.h"
#include "../lib/common/common_ipc.h"

void lock_worker_stats(int semid);
void unlock_worker_stats(int semid);
void notify_clock_in(int semid);
void wait_for_day_start(int semid);
void notify_client_served(int semid, int client_index);

#endif // WORKER_IPC_H