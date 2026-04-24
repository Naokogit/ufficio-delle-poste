#ifndef WORKER_CONDITIONS_H
#define WORKER_CONDITIONS_H

#include "../lib/ipc.h"
#include <stdbool.h>
#include <time.h>

/**
 * Verifica se il sportello (sportello) ha un cliente presente.
 * Restituisce true se un cliente è presente, false altrimenti.
 */
bool is_client_present(SimState* state, int sportello_index);

/**
 * Verifica se il worker può andare in pausa.
 * - Controlla se è passato abbastanza tempo dall'ultimo check pausa.
 * - Controlla che il sportello non abbia un cliente in servizio.
 */
bool can_take_break(SimState* state, int sportello_index, time_t now, time_t last_break_check);

#endif // WORKER_CONDITIONS_H
