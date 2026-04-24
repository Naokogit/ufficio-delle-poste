# Ufficio delle Poste

Progetto per il corso di Sistemi Operativi A.A. 2024/25

## Descrizione

Questo progetto implementa una simulazione di un ufficio postale, con processi direttore, erogatore ticket, operatori e utenti, secondo le specifiche del progetto.

## Requisiti di Sistema

- CMake (versione minima 3.28)
- GCC 14.2.0 o superiore
- GNU Make 4.3 o superiore
- Sistema operativo Linux

## Compilazione

Per compilare il progetto, seguire i seguenti passi:

1. Entrare nella directory del progetto
   ```bash
   cd ufficio-delle-poste
   ```
2. Generare i file di build con CMake:
   ```bash
   cmake .
   ```
3. Compilare il progetto:
    ```bash
   make
   ```
   Gli eseguibili verranno creati nella directory `bin/`

## Esecuzione
### Simulazione Principale
  Per avviare la simulazione dell'ufficio postale:
```bash
./bin/main *nome del file config.conf*
```
## Aggiunta nuovi utenti
Per aggiungere nuovi utenti alla simulazione in corso:
Aprire un nuovo terminale ed eseguire:
```bash
./bin/add_user
```

## Configurazione

I parametri di configurazione sono letti da file di configurazione situati all'interno dei file *.conf.

## Note di Sviluppo
Il codice è stato compilato con le seguenti opzioni:
```bash
Wvla -Wextra -Werror -D_GNU_SOURCE
```
Per garantire la portabilità e la correttezza del codice in ambiente POSIX.


## Decisioni Implementative

Per lo sviluppo del progetto abbiamo deciso di adottare principalmente semafori, memoria condivisa e code di messaggi per sincronizzare correttamente i processi coinvolti e coordinare il flusso della simulazione.

## Implementazione IPC
Per la gestione dell’IPC abbiamo scelto di centralizzare tutte le funzionalità in un modulo principale lib/ipc.c, dove vengono implementati i wrapper per le primitive delle system call IPC. In questo modo possiamo gestire in modo sicuro e strutturato operazioni come la creazione e l’utilizzo di semafori, la gestione della memoria condivisa e altre risorse IPC.

Su questo modulo base abbiamo poi costruito ulteriori livelli di astrazione dedicati ai singoli processi. Ogni processo ha infatti il proprio modulo specifico (ad esempio user_ipc.c), che si occupa di gestire le chiamate ai wrapper generici adattandole alle proprie esigenze, mantenendo così una buona chiarezza e coerenza nelle convenzioni usate.

Per le funzionalità comuni, che vengono condivise da più processi (ad esempio la sincronizzazione tra i giorni di simulazione o l’attesa dell’avvio), abbiamo realizzato un ulteriore modulo common_ipc.c, dove sono raccolti i wrapper condivisi utilizzati in fase di sincronizzazione generale.

### Risorse Condivise

Per quanto riguarda le risorse condivise, abbiamo deciso di utilizzare la memoria condivisa come principale meccanismo di scambio dati tra i processi. I dati condivisi sono definiti nella libreria lib/shared.h, dove abbiamo centralizzato tutte le strutture dati comuni.

La struttura principale che risiede in memoria condivisa è la SimState, che contiene lo stato globale della simulazione: il giorno corrente, il numero di processi avviati, i parametri di configurazione e le statistiche aggiornate. Questo approccio ci ha permesso di gestire in modo semplice e centralizzato lo stato condiviso tra tutti i processi.


### Semafori usati

Per la sincronizzazione abbiamo definito un set di semafori, dichiarati in ipc.h, ognuno con un ruolo preciso all’interno della simulazione.

   - **SEM_STATS_WORKER**: mutua esclusione sulla memoria condivisa per i worker.
   - **SEM_STATS_USER**: mutua esclusione sulla memoria condivisa per gli user.
   - **SEM_SIM_READY**: sincronizzazione dell’inizializzazione di tutti i processi.
   - **SEM_SIM_START**: avvio coordinato della simulazione.
   - **SEM_DAY_CHANGE**: sincronizzazione sul cambio del giorno.
   - **SEM_DAY_ENDING**: notifica ai processi che la giornata sta per finire (comunicata dal director).
   - **SEM_DAY_END**: notifica al director che tutti i processi hanno terminato le attività giornaliere.
   - **SEM_TIMB**: consente al supplier di iniziare solo dopo che tutti i worker hanno effettuato almeno un tentativo di accesso.
   - **SEM_USER_BASE**: gestisce la sincronizzazione individuale per ciascun user e l’esito delle richieste.


## Struttura del progetto

### Divisione delle responsabilità e modularità

Il progetto è stato organizzato in modo modulare, assegnando a ogni componente specifica la propria responsabilità.

Abbiamo mantenuto i file principali molto snelli, limitandoli a contenere solo il main() (ad esempio director.c), spostando invece la logica più complessa in moduli separati. Ad esempio, per il director, il modulo orchestrator.c gestisce l’avvio dei processi figli, la gestione dei segnali e delle risorse condivise, mentre simulation.c si occupa del ciclo di simulazione vero e proprio, gestendo il day loop e la sincronizzazione tra l’inizio e la fine delle giornate.

La stessa filosofia modulare è stata applicata anche ai processi user, worker e supplier, separando in modo ordinato la logica di simulazione, la gestione dell’IPC e le condizioni operative specifiche di ciascun processo.

### Logica utente e gestione delle richieste
Gli utenti decidono quotidianamente se recarsi in posta, basandosi su una probabilità individuale. Il primo giorno questa è inizializzata casualmente tra P_SERV_MIN e P_SERV_MAX. Nei giorni successivi, la probabilità aumenta se l’utente è andato in posta il giorno precedente, o diminuisce se ha scelto di non andare.

### Erogazione dei servizi
Il processo supplier, che utilizza una message queue per ricevere le richieste, dopo essersi sincronizzato con tutti gli operatori tramite un meccanismo di "timbratura", inizia a elaborare le richieste in coda. Per ogni richiesta:

- Se il servizio è disponibile e uno sportello è libero, l’utente viene servito.

- Se il servizio è disponibile ma nessuno sportello è libero, la richiesta viene reinserita in coda.

- Se il servizio non è erogato quel giorno, la richiesta viene rifiutata.

### Fine giornata e terminazione
Al termine di ogni giornata, il direttore attende la notifica di fine task da parte di tutti i processi attivi. Una volta ricevute tutte le conferme, legge le statistiche aggiornate dalla memoria condivisa, stampa i dati della giornata su file CSV e avvia la giornata successiva.

La simulazione può terminare in due casi:

Timeout: raggiunto il numero massimo di giorni (SIM_DURATION);
Explode: il numero di utenti in attesa nella coda supera la soglia definita (EXPLODE_THRESHOLD).