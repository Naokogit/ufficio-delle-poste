#include "../lib/ipc.h"
#include "orchestrator.h"
#include "simulation.h"
#include "director.h"

int main(int argc, char* argv[]) {
    srand(time(NULL) ^ getpid());

    char* exe_dir = get_executable_directory_or_exit();

    Config config = load_configuration_or_exit(exe_dir, argv);

    int shmid;
    SimState* state = initialize_shared_state(&shmid);
    state->config = config;
    state->initialized_count = 0;
    state->sim_running = 0;
    state->total_expected = total_processes(&config) + 1;

    Service* services = init_services();

    int request_msg_queue_id = get_message_queue(IPC_CREAT | 0666);

    int semid = initialize_semaphores(&config);
    
    install_director_signal_handlers(state, shmid, request_msg_queue_id, semid);

    ExecutablePaths paths = build_executable_paths(exe_dir);
    ProcessHandles handles = start_all_processes(&config, &paths);

    wait_for_initialization(state, semid);
    run_simulation(state, &config, services, semid);
    terminate_all_processes(&handles, &config);

    free(handles.supplier);
    free(handles.workers);
    free(handles.users);

    cleanup_ipc(state, shmid, request_msg_queue_id, semid);
    return 0;
}