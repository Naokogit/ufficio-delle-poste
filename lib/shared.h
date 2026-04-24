#ifndef SHARED_H
#define SHARED_H

#include <sys/types.h>
#include "../config/config.h"

#define MAX_SPORTELLI				30		        // Numero massimo sportelli disponibili
#define MAX_WORKERS					30		        // Numero massimo worker (operatori)
#define MAX_USERS					30		        // Numero massimo utenti/clienti
#define MAX_SERVICES				6		        // Numero massimo servizi offerti

/*
 * Statistiche individuali di ogni worker.
 * Permettono di monitorare attività e performance.
 */
typedef struct {
	pid_t		pid;						        // PID del worker (identificatore univoco)
	int			utenti_serviti;				        // Numero totale utenti serviti dal worker
	int			tempo_totale_erogazione;	        // Tempo complessivo (in secondi) dedicato all’erogazione servizi
	int			pause_effettuate;			        // Numero di pause effettuate dal worker
	int			giorni_attivo;				        // Numero di giorni in cui il worker è stato attivo
} WorkerStats;

/*
 * Statistiche individuali di ogni utente.
 * Raccoglie dati sull'attività e l’esperienza dell’utente nella simulazione.
 */
typedef struct {
	pid_t		pid;						        // PID dell’utente
	int			andato_in_posta;			        // Flag se l’utente si è recato in posta (1=si, 0=no)
	int			richieste_effetuate;		        // Numero richieste fatte
	int			richieste_eseguite;			        // Numero richieste evase con successo
	int			richieste_rifiutate;		        // Numero richieste rifiutate (es. coda piena)
	int			tempo_di_attesa;			        // Tempo totale di attesa (in minuti o unità di tempo simulato)
} UserStats;

typedef struct {
    // Giornalieri
    int utenti_serviti_giorno;
    int servizi_erogati_giorno;
    int servizi_non_erogati_giorno;
    int tempo_attesa_giorno;
    int tempo_erogazione_giorno;
    int pause_giorno;
    int operatori_attivi_giorno;
    int total_utenti_giorno;

    // Cumulativi
    int utenti_serviti_tot;
    int servizi_erogati_tot;
    int servizi_non_erogati_tot;
    int tempo_attesa_tot;
    int tempo_erogazione_tot;
    int pause_totali;
    int operatori_attivi_tot;
    int total_utenti_tot;

    // Medie
    double utenti_serviti_media;
    double servizi_erogati_media;
    double servizi_non_erogati_media;
    double tempo_attesa_medio_giorno;
    double tempo_attesa_medio_totale;
    double tempo_erogazione_medio_giorno;
    double tempo_erogazione_medio_totale;
    double pause_medie_giorno;
} DayStats;
/*
 * Struttura per la gestione degli sportelli.
 * Ogni sportello può offrire un servizio e tenere traccia del cliente attuale.
 */
typedef struct {
	int			id;								    // ID dello sportello
	int			servizio_id;					    // Tipo di servizio offerto allo sportello
	int			occupato;						    // -1 se libero, altrimenti PID del worker

	int			cliente_pid;					    // PID del cliente attualmente servito (-1 se nessuno)
	int			cliente_index;					    // Indice identificativo del cliente (usato internamente)
	int			cliente_servizio_id;			    // ID del servizio richiesto dal cliente
	int			cliente_orario;					    // Orario di arrivo del cliente (in minuti)
} Sportello;

/*
 * Stato condiviso della simulazione.
 * Struttura principale utilizzata in memoria condivisa per sincronizzazione e dati.
 */
typedef struct {
	volatile int	sim_running;					// Flag: simulazione in esecuzione (1) o terminata (0)
	volatile int	sim_duration;					// Durata totale simulazione (in giorni)
	volatile int	day;							// Giorno corrente della simulazione
	volatile int	day_ending;						// Flag: indicatore di fine giornata

	volatile int	initialized_count;				// Numero processi inizializzati
	int				total_expected;					// Numero totale processi attesi

	int				risultato_richiesta[MAX_USERS];	// Stato delle richieste per ogni utente
	int				servizio_in_erogazione[MAX_SERVICES]; // Indica se un servizio è attualmente in erogazione
	volatile int	timbratura_worker;				// Contatore o flag per sincronizzare i worker

	volatile int	users_aggiunti;					// Numero utenti aggiunti dinamicamente

	Config			config;	//char			config_path[1024];

	Sportello		sportelli[MAX_SPORTELLI];		// Array di sportelli
	WorkerStats		worker_stats[MAX_WORKERS];		// Statistiche per ogni worker
	UserStats		user_stats[MAX_USERS];			// Statistiche per ogni utente
} SimState;

/*
 * Chiavi per IPC: memoria condivisa e semafori
 */
#define SHM_KEY					0x1234	// Chiave per memoria condivisa principale

#endif
