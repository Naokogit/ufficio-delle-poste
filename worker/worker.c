#include "worker.h"

/* 
 * Questo file implementa il processo WORKER nel progetto di simulazione di un sistema a sportelli.
 * Ogni WORKER rappresenta un operatore che serve i clienti presso sportelli assegnati a specifici servizi.
 * 
 * Il WORKER:
 * - si inizializza e registra il proprio PID in una struttura condivisa;
 * - attende la partenza della simulazione;
 * - sceglie un servizio casuale da erogare;
 * - ciclicamente cerca uno sportello libero per quel servizio;
 * - serve i clienti simulando il tempo di servizio;
 * - segnala agli user la fine del servizio tramite semafori;
 * - può effettuare pause anticipate se previsto;
 * - comunica la fine di ogni giornata di lavoro al direttore tramite semafori;
 * - gestisce correttamente la terminazione tramite segnali.
 */


int main(int argc, char* argv[]) {
    // Seed casuale basato su tempo e PID, per evitare ripetizioni nella generazione random
    srand(time(NULL) ^ getpid());
    signal(SIGTERM, handle_sigterm);

    char* exe_dir = get_executable_directory_or_exit();
    
    int shmid = get_or_create_shared_memory(SHM_KEY, sizeof(SimState), 0666);
    SimState* state = attach_shared_memory(shmid);

    int semid = get_or_create_semaphore_set(REQUEST_SEM_KEY, 0, 0666);
    
    Config config = state->config;
    state_global = state; // salva puntatore globale per handler SIGTERM
    /*
    // Ottiene l'id della memoria condivisa dove si trova lo stato della simulazione
    int shmid = shmget(SHM_KEY, sizeof(SimState), 0666);
    if (shmid == -1) {
        perror("[WORKER] Errore shmget");
        return 1;
    }
    
    // Mappa la memoria condivisa e la assegna a state
    SimState* state = (SimState*) shmat(shmid, NULL, 0);
    if (state == (void*)-1) {
        perror("[WORKER] Errore shmat");
        return 1;
    }

    // Ottiene i semafori per la sincronizzazione delle richieste (4 semafori)
    int semid = semget(REQUEST_SEM_KEY, 0, 0666);
    if (semid == -1) {
        perror("[WORKER] Errore accesso semafori di sincronizzazione (REQUEST_SEM_KEY)");
        exit(EXIT_FAILURE);
    }
    */
    int worker_index = register_worker_in_stats(semid, state, &config);

    // Notifica al direttore che il worker è pronto tramite semaforo
    if(notify_ready(semid) == -1) {
        perror("[ERROR] Errore semop notify_ready");
        if (shmdt(state) == -1) perror("[ERROR] shmdt fallita dopo notify_ready");
        exit(EXIT_FAILURE);
    }



    // Attende che la simulazione venga avviata
    wait_for_simulation_start(semid);
    // CICLO PRINCIPALE: iterazione per ogni giorno di simulazione
    
    worker_simulation_loop(state, &config, semid, worker_index);

    // Disconnette la memoria condivisa
    /*if (shmdt(state) == -1) {
        perror("[WORKER] Errore durante shmdt");
    }*/
    return 0;
}
