#include "orchestrator.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <signal.h>

static SimState* g_state = NULL;
static int g_shmid = -1;
static int g_msqid = -1;
static int g_semid = -1;
/**
 * Avvia un processo figlio eseguendo il programma specificato.
 */
static pid_t start_process(const char* path) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("[ORCHESTRATOR] Errore fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        execl(path, path, NULL);
        perror("[ORCHESTRATOR] Errore exec");
        exit(EXIT_FAILURE);
    }
    return pid;
}

/**
 * Avvia più processi dello stesso tipo, salvando i PID in un array.
 */
pid_t* spawn_processes(const char* path, int count) {
    pid_t* pids = malloc(sizeof(pid_t) * count);
    if (!pids) {
        perror("[ORCHESTRATOR] Errore malloc spawn_processes");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < count; i++) {
        pids[i] = start_process(path);
    }

    return pids;
}

/**
 * Termina e attende la chiusura di più processi.
 */
void terminate_processes(pid_t* pids, int count) {
    for (int i = 0; i < count; i++) {
        kill(pids[i], SIGTERM);
    }

    for (int i = 0; i < count; i++) {
        waitpid(pids[i], NULL, 0);
    }
}

/**
 * Avvia tutti i processi figli richiesti dalla configurazione.
 */
ProcessHandles start_all_processes(const Config* config, const ExecutablePaths* paths) {
    ProcessHandles handles;

    handles.supplier = malloc(sizeof(pid_t));
    if (!handles.supplier) {
        perror("[ORCHESTRATOR] Errore malloc supplier");
        exit(EXIT_FAILURE);
    }
    handles.supplier[0] = start_process(paths->supplier);

    handles.workers     = spawn_processes(paths->worker, config->nof_workers);
    handles.users       = spawn_processes(paths->user, config->nof_users);

    return handles;
}

/**
 * Termina tutti i processi avviati, inclusi supplier, worker e user.
 */
void terminate_all_processes(const ProcessHandles* handles, const Config* config) {
    terminate_processes(handles->supplier, 1);
    terminate_processes(handles->workers, config->nof_workers);
    terminate_processes(handles->users,   config->nof_users);
}

/**
 * Attende che tutti i processi abbiano segnalato l'avvio tramite semaforo.
 */
void wait_for_initialization(SimState* state, int semid) {
    semaphore_op(semid, SEM_SIM_READY, -state->total_expected);
}

ExecutablePaths build_executable_paths(const char* exe_dir) {
    ExecutablePaths paths;

    snprintf(paths.worker, sizeof(paths.worker), "%s/worker", exe_dir);
    snprintf(paths.user, sizeof(paths.user), "%s/user", exe_dir);
    snprintf(paths.supplier, sizeof(paths.supplier), "%s/supplier", exe_dir);

    return paths;
}


void director_signal_handler(int signum) {
    printf("\n[DIRECTOR] Ricevuto segnale di terminazione (sig=%d). Cleanup risorse...\n", signum);
    fflush(stdout);
    
    cleanup_ipc(g_state, g_shmid, g_msqid, g_semid);

    exit(EXIT_SUCCESS);
}

void install_director_signal_handlers(SimState* state, int shmid, int msqid, int semid) {
    g_state = state;
    g_shmid = shmid;
    g_msqid = msqid;
    g_semid = semid;

    // Struttura per definire come il processo deve gestire il segnale
    struct sigaction sa;

    // Assegno come signal handler la funzione 'director_signal_handler'
    // Questa funzione verrà chiamata ogni volta che il processo riceve uno dei segnali registrati
    sa.sa_handler = director_signal_handler;

    // Inizializzo la maschera dei segnali a vuota:
    // durante l’esecuzione dell'handler NON vengono bloccati altri segnali.
    // Se volessimo bloccare altri segnali durante l’esecuzione, li aggiungeremmo qui.
    sigemptyset(&sa.sa_mask);

    // Nessuna flag speciale per la gestione dei segnali (comportamento standard)
    sa.sa_flags = 0;

    // Intercettiamo sia SIGINT che SIGTERM
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
}