#ifndef SIMULATION_IPC_H
#define SIMULATION_IPC_H


#include "../config/config.h"
#include "../lib/shared.h"
#include "../lib/ipc.h"


void signal_simulation_start(int semid, int total_expected);

void notify_users_in_attesa(int semid, Config* config, SimState* state);
void wait_for_end_of_day(int semid, int total_expected);
void notify_end_of_day_to_all(int semid, int total_expected);
void notify_new_day(int semid, int total_expected);
void release_waiting_processes(int semid, int total_expected, Config* config);
void notify_users_in_attesa(int semid, Config* config, SimState* state);
void reset_day_ending_semaphore(int semid);
void reset_timbri_semaphore(int semid);
void reset_semaphores_for_new_day(int semid);
void clear_request_queue(void);
#endif // SIMULATION_IPC_H
