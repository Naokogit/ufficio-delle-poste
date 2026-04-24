#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h> 
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>
#include <stdbool.h>
#include <time.h>

#include "supplier_ipc.h"
#include "supplier_conditions.h"
#include "../lib/utils/path_utils.h"
#include "../lib/shared.h"
#include "../lib/ipc.h"

extern SimState* state_global;

void handle_sigterm(int signum);
void supplier_simulation_loop(SimState* state, const Config* config, int semid, int msqid);
void process_requests_for_day(SimState* state, const Config* config, int semid, int msqid);
void handle_single_request(SimState* state, const Config* config, int semid, int msqid, RequestMsg* msg);
