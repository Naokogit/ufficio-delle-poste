#include "user_simulation.h"

SimState* state_global = NULL;

void handle_sigterm(int signum) {
    if (state_global != NULL) shmdt(state_global);
    exit(0);
}

int register_user_in_stats(int semid, SimState* state, const Config* config) {

    lock_user_stats(semid);

    int user_index = -1;
    for (int i = 0; i < config->nof_users + config->nof_extra_users; i++) {
        if (state->user_stats[i].pid == 0) {
            state->user_stats[i].pid = getpid();
            state->user_stats[i].andato_in_posta = 0;
            state->user_stats[i].richieste_effetuate = 0;
            state->user_stats[i].richieste_eseguite = 0;
            state->user_stats[i].richieste_rifiutate = 0;
            state->user_stats[i].tempo_di_attesa = 0;
            user_index = i;
            break;
        }
    }

    unlock_user_stats(semid);

    if (user_index == -1) {
        fprintf(stderr, "[USER %d] Nessuno slot disponibile in user_stats\n", getpid());
        exit(EXIT_FAILURE);
    }

    return user_index;
}

long wait_for_response_time(int semid, int user_index) {
    struct timeval start, end;
    gettimeofday(&start, NULL);

    wait_for_user_slot_response(semid, user_index);

    gettimeofday(&end, NULL);

    long long elapsed_ns = ((end.tv_sec - start.tv_sec) * 1e9) + ((end.tv_usec - start.tv_usec) * 1e3);
    return elapsed_ns;
}

void update_request_stats(SimState* state, const Config* config, int user_index, long elapsed_ns) {
    int minuti_simulati = elapsed_ns / config->nanosec_per_minute;
    int esito = state->risultato_richiesta[user_index];

    if (esito == 1) {
        state->user_stats[user_index].richieste_eseguite++;
        state->user_stats[user_index].tempo_di_attesa += minuti_simulati;
    } else {
        state->user_stats[user_index].richieste_rifiutate++;
    }
}


void compensate_request_mismatch(SimState* state, int user_index, int richieste_inviate) {
    int somma_richieste = 
        state->user_stats[user_index].richieste_eseguite + 
        state->user_stats[user_index].richieste_rifiutate;

    if (richieste_inviate > somma_richieste) {
        state->user_stats[user_index].richieste_rifiutate += richieste_inviate - somma_richieste;
    }
}

RequestMsg prepare_request(int index) {
    RequestMsg msg = {
        .mtype = REQUEST_MTYPE,
        .pid_user = getpid(),
        .servizio_id = rand() % NUM_SERVICES,
        .orario_minuto = rand() % MINUTES_IN_DAY,
        .index = index
    };
    return msg;
}

void user_simulation_loop(SimState* state, const Config* config, int user_index, int semid, int msqid) {   
    // Inizializza variabili per gestione probabilità di andare in posta
    float p_serv = 0.6f;
    float delta = 0.05f;
    
    while (state->sim_running) {
        int day = wait_for_new_day(semid, state);
        if (day > config->sim_duration) break;

        // Passiamo l'indirizzo di p_serv perché lo andiamo a modificare in modo dinamico la probabilità di andare in posta
        if (should_user_go_to_poste(day, &p_serv, delta, config)) {
            state->user_stats[user_index].andato_in_posta++;
            handle_user_requests(state, config, user_index, semid, msqid);
        }
        
        wait_and_notify_end_of_day(semid);
    }

    /*if (shmdt(state) == -1) {
        perror("[WORKER] Errore durante shmdt");
    }*/
}

void handle_user_requests(SimState* state, const Config* config, int user_index, int semid, int msqid) {
    int num_richieste = rand() % config->n_request + 1;
    state->user_stats[user_index].richieste_effetuate = num_richieste;

    for (int i = 0; i < num_richieste && !state->day_ending; i++) {
        RequestMsg msg = prepare_request(i);

        if (send_request(msqid, &msg) == -1) break;

        long elapsed_ns = wait_for_response_time(semid, user_index);
        update_request_stats(state, config, user_index, elapsed_ns);
    }

    compensate_request_mismatch(state, user_index, num_richieste);
}
