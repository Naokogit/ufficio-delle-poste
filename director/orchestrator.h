#ifndef ORCHESTRATOR_H
#define ORCHESTRATOR_H

#include "../config/config.h"
#include "../lib/shared.h"
#include "../lib/ipc.h"


#define MAX_EXEC_PATH 512

/*
    In ProcessHandlers abbiamo i pid dei processi che avviamo
*/
typedef struct {
    pid_t* supplier;
    pid_t* workers;
    pid_t* users;
} ProcessHandles;

typedef struct {
    char worker[MAX_EXEC_PATH];
    char user[MAX_EXEC_PATH];
    char supplier[MAX_EXEC_PATH];
} ExecutablePaths;

pid_t* spawn_processes(const char* path, int count);
void terminate_processes(pid_t* pids, int count);

ProcessHandles start_all_processes(const Config* config, const ExecutablePaths* paths);
void terminate_all_processes(const ProcessHandles* handles, const Config* config);

void wait_for_initialization(SimState* state, int semid);

ExecutablePaths build_executable_paths(const char* exe_dir);

void install_director_signal_handlers(SimState* state, int shmid, int msqid, int semid);

#endif
