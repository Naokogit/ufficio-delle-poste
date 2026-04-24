#include "worker_simulation.h"

SimState* state_global = NULL;

void handle_sigterm(int signum) {
    if (state_global != NULL) shmdt(state_global);
    exit(0);
}

int register_worker_in_stats(int semid, SimState* state, const Config* config) {

    lock_worker_stats(semid);

    int worker_index = -1;
    for (int i = 0; i < config->nof_workers; i++) {
        if (state->worker_stats[i].pid == 0) {
            state->worker_stats[i].pid = getpid();
            state->worker_stats[i].utenti_serviti = 0;
            state->worker_stats[i].tempo_totale_erogazione = 0;
            state->worker_stats[i].pause_effettuate = 0;
            state->worker_stats[i].giorni_attivo = 0;
            worker_index = i;
            break;
        }
    }

    unlock_worker_stats(semid);

    if (worker_index == -1) {
        fprintf(stderr, "[WORKER %d] Nessuno slot disponibile nelle statistiche\n", getpid());
        exit(EXIT_FAILURE);
    }

    return worker_index;
}

void worker_simulation_loop(SimState* state, const Config* config, int semid, int worker_index) {
    Service* services = init_services();
    int servizio_index = rand() % NUM_SERVICES;

    int pause_effettuate = 0;
    time_t ultimo_check_pausa = time(NULL);

    while (state->sim_running) {
        int day = wait_for_new_day(semid, state);
        if (day > config->sim_duration) break;

        int sportello_index = find_available_sportello(state, config, servizio_index, semid);

        if (sportello_index != -1) {
            state->worker_stats[worker_index].giorni_attivo++;
            handle_worker_day(state, config, semid, services, worker_index, sportello_index, servizio_index, &pause_effettuate, &ultimo_check_pausa);
        }

        if (sportello_index != -1) {
            reset_sportello(state, sportello_index);
        }

        wait_and_notify_end_of_day(semid);
    }
}


void reset_sportello(SimState* state, int sportello_index) {
    state->sportelli[sportello_index].cliente_pid = -1;
    state->sportelli[sportello_index].cliente_servizio_id = -1;
    state->sportelli[sportello_index].cliente_orario = -1;
    state->sportelli[sportello_index].cliente_index = -1;
}

bool attempt_worker_break(SimState* state, const Config* config, int servizio_index, int* pause_effettuate,
time_t* ultimo_check_pausa, int* sportello_index, int worker_index) {
    if (*pause_effettuate >= config->nof_pause) return false;

    time_t now = time(NULL);
    if (can_take_break(state, *sportello_index, now, *ultimo_check_pausa)) {
        *ultimo_check_pausa = now;
        // Probabilità del 2% di fare pausa
        if ((rand() % 100) < 2) {
            state->sportelli[*sportello_index].occupato = -1;
            state->servizio_in_erogazione[servizio_index]--;
            *sportello_index = -1;
            (*pause_effettuate)++;
            state->worker_stats[worker_index].pause_effettuate++;
            return true;
        }
    }
    return false;
}
void simulate_client_service(SimState* state, const Config* config, int semid, Service* services, int worker_index, int sportello_index) {
    int client_index = state->sportelli[sportello_index].cliente_index;
    int client_service = state->sportelli[sportello_index].cliente_servizio_id;

    //printf("Simulo per %d - Servizio: %d\n", client_index, client_service);
    int service_time = get_time_offset(services[client_service].time);
    int64_t ns_totali = service_time * (int64_t)config->nanosec_per_minute;
    //printf("%d, %d, %ld, %ld\n", services[client_service].time, service_time,(int64_t)config->nanosec_per_minute,ns_totali);

    struct timespec ts;
    ts.tv_sec = ns_totali / 1000000000;
    ts.tv_nsec = ns_totali % 1000000000;
    nanosleep(&ts, NULL);

    if (client_index != -1) {
        state->risultato_richiesta[client_index] = 1;
        notify_client_served(semid, client_index);
    }

    reset_sportello(state, sportello_index);
    state->worker_stats[worker_index].utenti_serviti++;
    state->worker_stats[worker_index].tempo_totale_erogazione += service_time;
}

int find_available_sportello(SimState* state, const Config* config, int servizio_index, int semid) {
    int sportello_index = -1;
    int clocked_in = 0;

    while (!state->day_ending && sportello_index == -1) {
        for (int i = 0; i < config->nof_workers_seats; i++) {
            if (state->sportelli[i].servizio_id == servizio_index && state->sportelli[i].occupato == -1) {
                state->sportelli[i].occupato = getpid();
                sportello_index = i;
                state->servizio_in_erogazione[servizio_index]++;
                break;
            }
        }

        if (!clocked_in) {
            notify_clock_in(semid);
            clocked_in = 1;
        }

        if (sportello_index == -1) {
            struct timespec ts = {0, 10000000}; // 10ms
            nanosleep(&ts, NULL);
        }
    }
    return sportello_index;
}


void handle_worker_day(SimState* state, const Config* config, int semid, Service* services, int worker_index, int sportello_index, int servizio_index, int* pause_effettuate, time_t* ultimo_check_pausa) {
    while (state->sim_running && !state->day_ending) {
        if (is_client_present(state, sportello_index)) {
            simulate_client_service(state, config, semid, services, worker_index, sportello_index);
        }

        if (attempt_worker_break(state, config, servizio_index, pause_effettuate, ultimo_check_pausa, &sportello_index, worker_index)) {
            break;
        }
    }
}
