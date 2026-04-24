#include "ipc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>

/**
 * Rimuove un segmento di memoria condivisa esistente, se presente.
 */
int remove_existing_shared_memory(key_t key) {
    int old_shmid = shmget(key, 0, 0666);
    if (old_shmid != -1) {
        shmctl(old_shmid, IPC_RMID, NULL);
        return 1;
    }
    return 0;
}

/**
 * Crea un nuovo segmento di memoria condivisa.
 */
int create_shared_memory(size_t size) {
    int shmid = shmget(SHM_KEY, size, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("[IPC] Errore creazione shared memory");
        exit(EXIT_FAILURE);
    }
    return shmid;
}

int get_or_create_shared_memory(key_t key, size_t size, int flags) {
    int shmid = shmget(key, size, flags);
    if (shmid == -1) {
        perror("[IPC] Errore shmget");
        exit(EXIT_FAILURE);
    }
    return shmid;
}


/**
 * Esegue l'attach di un segmento di memoria condivisa.
 */
SimState* attach_shared_memory(int shmid) {
    SimState* state = (SimState*) shmat(shmid, NULL, 0);
    if (state == (void*) -1) {
        perror("[IPC] Errore attach shared memory");
        exit(EXIT_FAILURE);
    }
    return state;
}

/**
 * Crea, attacha e azzera un SimState nella memoria condivisa.
 */
SimState* initialize_shared_state(int* shmid_out) {
    remove_existing_shared_memory(SHM_KEY);

    int shmid = create_shared_memory(sizeof(SimState));
    SimState* state = attach_shared_memory(shmid);

    memset(state, 0, sizeof(SimState));

    if (shmid_out) {
        *shmid_out = shmid;
    }

    return state;
}

/**
 * Ritorna l'ID della message queue. Termina il processo in caso di errore.
 */
int get_message_queue(int flags) {
    int msqid = msgget(REQUEST_MSG_KEY, flags);
    if (msqid == -1) {
        perror("[IPC] Errore creazione/accesso message queue");
        exit(EXIT_FAILURE);
    }
    return msqid;
}

/**
 * Esegue un'operazione su un singolo semaforo.
 */
int semaphore_op(int semid, unsigned short sem_num, short sem_op) {
    struct sembuf operation = { sem_num, sem_op, 0 };
    if (semop(semid, &operation, 1) == -1) {
        perror("[IPC] Errore operazione su semaforo");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int set_semaphore(int semid, int semnum, int value) {
    if (semctl(semid, semnum, SETVAL, value) == -1) {
        perror("[IPC] Errore semctl SETVAL");
        exit(EXIT_FAILURE);
    }
    return 0;
}

/*
int create_set_semaphore(key_t key, int n_semaphores, int flags) {
    int semid = semget(key, n_semaphores, flags);
    if (semid == -1) {
        perror("[IPC] Errore creazione/accesso semafori con semget");
        exit(EXIT_FAILURE);
    }
    return semid;
}
/**
 * Ritorna l'ID del set di semafori. Termina il processo in caso di errore.
 */
/*
int get_semaphores(int n, int flags) {
    int semid = semget(REQUEST_SEM_KEY, n, flags);
    if (semid == -1) {
        perror("[IPC] Errore accesso semafori");
        exit(EXIT_FAILURE);
    }
    return semid;
}
*/
int get_or_create_semaphore_set(key_t key, int n_semaphores, int flags) {
    int semid = semget(key, n_semaphores, flags);
    if (semid == -1) {
        perror("[IPC] Errore semget");
        exit(EXIT_FAILURE);
    }
    return semid;
}

void initialize_semaphore_array(int semid, int start, int count, int value) {
    for (int i = 0; i < count; i++) {
        set_semaphore(semid, start + i, value);
    }
}

/**
 * Notifica che il processo è pronto (incrementa SEM_SIM_READY).
 */
int notify_ready(int semid) {
    return semaphore_op(semid, SEM_SIM_READY, 1);
}

/**
 * Inizializza tutti i semafori necessari per la simulazione.
 */
void initialize_simulation_semaphores(int semid, Config* config) {
    set_semaphore(semid, SEM_STATS_WORKER, 1);
    set_semaphore(semid, SEM_STATS_USER, 1);

    set_semaphore(semid, SEM_DAY_END, 0);
    set_semaphore(semid, SEM_DAY_ENDING, 0);
    set_semaphore(semid, SEM_SIM_START, 0);
    set_semaphore(semid, SEM_DAY_CHANGE, 0);
    set_semaphore(semid, SEM_TIMB, 0);

    int users = config->nof_extra_users + config->nof_users;

    initialize_semaphore_array(semid, SEM_USER_BASE, users, 0);

}

int initialize_semaphores(Config* config) {
    // Rimuovi vecchio set se esiste
    int old_semid = semget(REQUEST_SEM_KEY, 0, 0666);
    if (old_semid != -1) {
        set_semaphore(old_semid, 0, IPC_RMID);
    }

    int total_sems = SEM_USER_BASE + config->nof_users + config->nof_extra_users;

    int semid = get_or_create_semaphore_set(REQUEST_SEM_KEY, total_sems, IPC_CREAT | 0666);

    initialize_simulation_semaphores(semid, config);
    return semid;
}

int semaphore_op_array(int semid, struct sembuf* ops, size_t n_ops) {
    if (semop(semid, ops, n_ops) == -1) {
        perror("[IPC] Errore semop array");
        exit(EXIT_FAILURE);
    }
    return 0;
}


void cleanup_shared_memory(SimState* state, int shmid) {
    if (shmdt(state) == -1) {
        perror("[IPC] Errore detach SHM");
        exit(EXIT_FAILURE);
    }
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("[IPC] Errore rimozione SHM");
        exit(EXIT_FAILURE);
    }
}

void cleanup_message_queue(int msqid) {
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("[IPC] Errore rimozione coda messaggi");
    }
}

void cleanup_semaphores(int semid) {
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("[IPC] Errore rimozione semafori");
        exit(EXIT_FAILURE);
    }
}

void cleanup_ipc(SimState* state, int shmid, int msqid, int semid) {
    cleanup_shared_memory(state, shmid);
    cleanup_message_queue(msqid);
    cleanup_semaphores(semid);
}
