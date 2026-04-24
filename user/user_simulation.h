#ifndef USER_SIMULATION_H
#define USER_SIMULATION_H

#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/msg.h> 

#include "user_decision.h"
#include "user_ipc.h"
#include "../lib/shared.h"
#include "../lib/services.h"
#include "../lib/ipc.h"
#include "../lib/utils/path_utils.h"
#include "../lib/macros.h"

extern SimState* state_global;

void handle_sigterm(int signum);

int register_user_in_stats(int semid, SimState* state, const Config* config);
long wait_for_response_time(int semid, int user_index);
void update_request_stats(SimState* state, const Config* config, int user_index, long elapsed_ns);
void compensate_request_mismatch(SimState* state, int user_index, int richieste_inviate);
RequestMsg prepare_request(int index);
void user_simulation_loop(SimState* state, const Config* config, int user_index, int semid, int msqid);
void handle_user_requests(SimState* state, const Config* config, int user_index, int semid, int msqid);

#endif //USER_SIMULATION_H