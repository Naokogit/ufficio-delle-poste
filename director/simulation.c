#include "simulation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <sys/msg.h>
#include <unistd.h>

#include "../lib/services.h"
#include "../lib/utils/path_utils.h"
#include "../statistics/statistics.h"

TerminationCause termination_cause = TERMINATION_NONE;
struct msqid_ds buf;
RequestMsg msg;
DayStats day_stats;


void run_simulation(SimState* state, Config* config, Service* services, int semid) {
    int sim_duration = config->sim_duration;
    int nanosec_per_minute = config->nanosec_per_minute;
    int explode_threshold = config->explode_threshold;
    int total_expected = total_processes(config) + 1; // +1 supplier

    state->sim_running = 1;

    // Sblocca tutti i processi per l'inizio della simulazione
    signal_simulation_start(semid, total_expected);


    // Day Loop
    for (int day = 1; day <= sim_duration; day++) {
        start_new_day(state, semid, config, day);

        int terminated = simulate_day_minutes(nanosec_per_minute, explode_threshold, semid, total_expected, config, state);
        if (terminated) break; // Usciamo dal day loop perché c'è stato explode

        conclude_day(semid, total_expected, state, config, day);
    }

    if (termination_cause == TERMINATION_NONE)
        termination_cause = TERMINATION_TIMEOUT;

    print_simulation_end_banner();
}


void broadcast_termination(int semid, int total_expected, Config* config, SimState* state) {
    release_waiting_processes(semid, total_expected, config);

    state->sim_running = 0;
    termination_cause = TERMINATION_EXPLODE;
}



void start_new_day(SimState* state, int semid, Config* config, int day) {

    print_new_day_banner(day);

    reset_semaphores_for_new_day(semid);
    
    state->day_ending = 0;
    state->day = day;

    // Inizializza sportelli
    for (int i = 0; i < config->nof_workers_seats; i++) {
        state->sportelli[i].id = i;
        state->sportelli[i].servizio_id = rand() % NUM_SERVICES;
        state->sportelli[i].occupato = -1;
        state->sportelli[i].cliente_pid = -1;
        state->sportelli[i].cliente_servizio_id = -1;
        state->sportelli[i].cliente_orario = -1;
    }

    int total_expected = config->nof_workers + config->nof_users + state->users_aggiunti + 1;
    notify_new_day(semid, total_expected);
}

int should_explode(int explode_threshold, int* utenti_in_attesa_out) {
    int msqid = msgget(REQUEST_MSG_KEY, 0666);
    if (msqid == -1) {
        perror("[EXPLODE] Errore msgget");
        return 0;
    }

    struct msqid_ds buf;
    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("[EXPLODE] Errore msgctl IPC_STAT");
        return 0;
    }

    if (utenti_in_attesa_out) {
        *utenti_in_attesa_out = buf.msg_qnum;
    }

    return buf.msg_qnum > explode_threshold;
}

int simulate_day_minutes(int nanosec_per_minute, int explode_threshold, int semid, int total_expected, Config* config, SimState* state) {
    for (int minute = 1; minute <= MINUTES_IN_DAY; minute++) {
        struct timespec ts = {
            .tv_sec = nanosec_per_minute / 1000000000,
            .tv_nsec = nanosec_per_minute % 1000000000
        };
        nanosleep(&ts, NULL);

        int utenti_attesa;
        if (should_explode(explode_threshold, &utenti_attesa)) {
            printf("[DIRETTORE] TERMINAZIONE PER EXPLODE: utenti in attesa = %d (threshold = %d)\n",
                   utenti_attesa, explode_threshold);
            fflush(stdout);

            broadcast_termination(semid, total_expected, config, state);
            return 1; // terminated early
        }
    }
    return 0; // giornata completata
}



void conclude_day(int semid, int total_expected, SimState* state, Config* config, int day) {
    state->day_ending = 1;
    //semctl(semid, SEM_DAY_CHANGE, SETVAL, 0);
    set_semaphore(semid, SEM_DAY_CHANGE, 0);

    clear_request_queue();
    notify_users_in_attesa(semid, config, state);
    notify_end_of_day_to_all(semid, total_expected);
    wait_for_end_of_day(semid, total_expected);
    save_and_print_stats(state, config, day);
    memset(state->servizio_in_erogazione, 0, sizeof(int) * NUM_SERVICES);
    print_end_day_banner(day);
}

void save_and_print_stats(SimState* state, Config* config, int day) {
    compute_day_stats(&day_stats, state, config, day);

    char stats_path[1060];
    snprintf(stats_path, sizeof(stats_path), "%s/statistiche.csv", get_executable_directory_or_exit());

    write_stats_to_csv(stats_path, day, &day_stats);
    print_stats(day, &day_stats);
}


void print_new_day_banner(int day) {
    printf("\n========================================\n");
    printf("=           INIZIO GIORNO %3d          =\n", day);
    printf("========================================\n");
}
void print_end_day_banner(int day) {
    printf("\n========================================\n");
    printf("=           FINE GIORNO %3d            =\n", day);
    printf("========================================\n");
}
void print_simulation_end_banner() {
    printf("\n===== SIMULAZIONE TERMINATA =====\n");
    switch (termination_cause) {
        case TERMINATION_TIMEOUT:
            printf("[DIRETTORE] Simulazione terminata per timeout.\n");
            break;
        case TERMINATION_EXPLODE:
            printf("[DIRETTORE] Simulazione terminata per sovraffollamento (explode).\n");
            break;
        default:
            printf("[DIRETTORE] Causa di terminazione sconosciuta.\n");
    }
}