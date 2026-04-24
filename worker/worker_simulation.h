#ifndef WORKER_SIMULATION_H
#define WORKER_SIMULATION_H

#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/msg.h> 

#include "worker_ipc.h"
#include "worker_conditions.h"
#include "../lib/shared.h"
#include "../lib/services.h"
#include "../lib/ipc.h"
#include "../lib/utils/path_utils.h"
#include "../lib/macros.h"


#define BREAK_PROBABILITY 20

extern SimState* state_global;

void handle_sigterm(int signum);

int register_worker_in_stats(int semid, SimState* state, const Config* config);
void worker_simulation_loop(SimState* state, const Config* config, int semid, int worker_index);
void reset_sportello(SimState* state, int sportello_index);
bool attempt_worker_break(SimState* state, const Config* config, int servizio_index, int* pause_effettuate, time_t* ultimo_check_pausa, int* sportello_index, int worker_index);
void simulate_client_service(SimState* state, const Config* config, int semid, Service* services, int worker_index, int sportello_index);
int find_available_sportello(SimState* state, const Config* config, int servizio_index, int semid);
void handle_worker_day(SimState* state, const Config* config, int semid, Service* services, int worker_index, int sportello_index, int servizio_index, int* pause_effettuate, time_t* ultimo_check_pausa);
#endif // WORKER_SIMULATION_H