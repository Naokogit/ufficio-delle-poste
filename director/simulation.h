#ifndef SIMULATION_H
#define SIMULATION_H

#include "../config/config.h"
#include "../lib/shared.h"
#include "../lib/ipc.h"
#include "../lib/services.h"
#include "../lib/macros.h"

#include "simulation_ipc.h"
#include "orchestrator.h"

typedef enum {
    TERMINATION_NONE,
    TERMINATION_TIMEOUT,
    TERMINATION_EXPLODE
} TerminationCause;


/**
 * Avvia l'intera simulazione.
 * Coordina i giorni, gli eventi e la terminazione.
 */
void run_simulation(SimState* state, Config* config, Service* services, int semid);

/**
 * Inizializza lo stato per l'inizio di un nuovo giorno di simulazione.
 */
void start_new_day(SimState* state, int semid, Config* config, int day);

/**
 * Restituisce true se il numero di utenti in attesa supera la soglia "explode".
 */
int should_explode(int explode_threshold, int* utenti_in_attesa_out);

/**
 * Invia segnali di terminazione a tutti i processi in caso di "explode".
 */
void broadcast_termination(int semid, int total_expected, Config* config, SimState* state);



int simulate_day_minutes(int nanosec_per_minute, int explode_threshold, int semid, int total_expected, Config* config, SimState* state);
void conclude_day(int semid, int total_expected, SimState* state, Config* config, int day);



void save_and_print_stats(SimState* state, Config* config, int day);
void print_new_day_banner(int day);
void print_end_day_banner(int day);
void print_simulation_end_banner();
#endif // SIMULATION_H
