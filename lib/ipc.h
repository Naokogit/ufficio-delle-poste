#ifndef IPC_H
#define IPC_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>

#include "../config/config.h"
#include "shared.h"


/*
 * Chiavi IPC (Inter-Process Communication)
 */
#define REQUEST_MSG_KEY  0x8765     // Message queue delle richieste
#define REQUEST_SEM_KEY  0x4321     // Set di semafori
#define SHM_KEY          0x1234     // Memoria condivisa per SimState

/*
 * Indici dei semafori nel set
 */

#define SEM_STATS_WORKER       0
#define SEM_STATS_USER         1
#define SEM_SIM_READY          2
#define SEM_SIM_START          3
#define SEM_DAY_CHANGE         4
#define SEM_DAY_ENDING         5
#define SEM_DAY_END            6
#define SEM_TIMB               7
#define SEM_USER_BASE          8 // Gli utenti iniziano da qui

/*
 * Tipo messaggio usato nella coda
 */
typedef struct {
    long mtype;           // Obbligatoriamente > 0
    int pid_user;
    int servizio_id;
    int orario_minuto;
    int index;
} RequestMsg;

#define REQUEST_MTYPE 1 // Tipo standard per i messaggi utente→supplier

/*
 * Funzioni IPC esposte
 */

// Shared memory
int remove_existing_shared_memory(key_t key);
int create_shared_memory(size_t size);
int get_or_create_shared_memory(key_t key, size_t size, int flags);
SimState* attach_shared_memory(int shmid);
SimState* initialize_shared_state(int* shmid_out);

// Message queue
int get_message_queue(int flags);

// Semaphores
int get_or_create_semaphore_set(key_t key, int n_semaphores, int flags);
void initialize_semaphore_array(int semid, int start, int count, int value);
int semaphore_op(int semid, unsigned short sem_num, short sem_op);
int set_semaphore(int semid, int semnum, int value);
int notify_ready(int semid);
int semaphore_op_array(int semid, struct sembuf* ops, size_t n_ops);
void initialize_simulation_semaphores(int semid, Config* config);
int initialize_semaphores(Config* config);
void cleanup_ipc(SimState* state, int shmid, int msqid, int semid);
#endif // IPC_H
