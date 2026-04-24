#include "statistics.h"

void compute_day_stats(DayStats* stats, SimState* state, Config* config, int giorno) {
    // Azzero i dati giornalieri (NON azzero i totali)
    stats->utenti_serviti_giorno = 0;
    stats->servizi_erogati_giorno = 0;
    stats->servizi_non_erogati_giorno = 0;
    stats->tempo_attesa_giorno = 0;
    stats->tempo_erogazione_giorno = 0;
    stats->pause_giorno = 0;
    stats->operatori_attivi_giorno = 0;
    stats->total_utenti_giorno = 0;

    // Dati dai worker
    for (int i = 0; i < config->nof_workers; i++) {
        WorkerStats* w = &state->worker_stats[i];
        stats->utenti_serviti_giorno += w->utenti_serviti;
        stats->tempo_erogazione_giorno += w->tempo_totale_erogazione;
        stats->pause_giorno += w->pause_effettuate;
        if (w->giorni_attivo >= 1) {
            stats->operatori_attivi_giorno++;
            w->giorni_attivo = 0;
        }
        w->utenti_serviti = 0;
        w->tempo_totale_erogazione = 0;
    }

    // Dati dagli utenti
    for (int i = 0; i < config->nof_users; i++) {
        UserStats* u = &state->user_stats[i];
        if (u->andato_in_posta) stats->total_utenti_giorno++;
        stats->servizi_erogati_giorno += u->richieste_eseguite;
        stats->servizi_non_erogati_giorno += u->richieste_rifiutate;
        stats->tempo_attesa_giorno += u->tempo_di_attesa;
        u->richieste_eseguite = 0;
        u->richieste_rifiutate = 0;
        u->tempo_di_attesa = 0;
        u->andato_in_posta = 0;
    }

    // Aggiorna i cumulativi
    stats->utenti_serviti_tot += stats->utenti_serviti_giorno;
    stats->servizi_erogati_tot += stats->servizi_erogati_giorno;
    stats->servizi_non_erogati_tot += stats->servizi_non_erogati_giorno;
    stats->tempo_attesa_tot += stats->tempo_attesa_giorno;
    stats->tempo_erogazione_tot += stats->tempo_erogazione_giorno;
    stats->pause_totali += stats->pause_giorno;
    stats->operatori_attivi_tot += stats->operatori_attivi_giorno;
    stats->total_utenti_tot += stats->total_utenti_giorno;

    // Calcolo delle medie cumulative
    stats->utenti_serviti_media = (double)stats->utenti_serviti_tot / giorno;
    stats->servizi_erogati_media = (double)stats->servizi_erogati_tot / giorno;
    stats->servizi_non_erogati_media = (double)stats->servizi_non_erogati_tot / giorno;

    stats->tempo_attesa_medio_totale = (stats->total_utenti_tot > 0) ?
        (double)stats->tempo_attesa_tot / stats->total_utenti_tot : 0;

    stats->tempo_attesa_medio_giorno = 
        (double)stats->tempo_attesa_giorno / stats->total_utenti_giorno;

    stats->tempo_erogazione_medio_totale = (stats->utenti_serviti_tot > 0) ?
        (double)stats->tempo_erogazione_tot / stats->utenti_serviti_tot : 0;

    stats->tempo_erogazione_medio_giorno = (stats->utenti_serviti_giorno > 0) ?
        (double)stats->tempo_erogazione_giorno / stats->utenti_serviti_giorno : 0;

    stats->pause_medie_giorno = (stats->operatori_attivi_giorno > 0) ?
        (double)stats->pause_giorno / stats->operatori_attivi_giorno : 0;
}



void write_stats_to_csv(const char* filename, int giorno, DayStats* stats) {
    FILE* f = fopen(filename, giorno == 1 ? "w" : "a");
    if (!f) {
        perror("[DIRETTORE] Errore apertura file CSV");
        return;
    }

    if (giorno == 1) {
        fprintf(f,
            "Giorno;UtentiServitiTot;UtentiServitiMedia;ServiziErogatiTot;ServiziNonErogatiTot;"
            "ServiziErogatiMedia;ServiziNonErogatiMedia;TempoAttesaMedioTotale;TempoAttesaMedioGiorno;"
            "TempoErogazioneMedioTotale;TempoErogazioneMedioGiorno;OperatoriAttiviGiorno;OperatoriAttiviTot;"
            "PauseMedieGiorno;PauseTotali\n"
        );
    }

    fprintf(f,
        "%d;%d;%.2f;%d;%d;%.2f;%.2f;",
        giorno,
        stats->utenti_serviti_tot,
        stats->utenti_serviti_media,
        stats->servizi_erogati_tot,
        stats->servizi_non_erogati_tot,
        stats->servizi_erogati_media,
        stats->servizi_non_erogati_media
    );

    fprintf(f,
        "%.2f;%.2f;%.2f;%.2f;%d;%d;%.2f;%d\n",
        stats->tempo_attesa_medio_totale,
        stats->tempo_attesa_medio_giorno,
        stats->tempo_erogazione_medio_totale,
        stats->tempo_erogazione_medio_giorno,
        stats->operatori_attivi_giorno,
        stats->operatori_attivi_tot,
        stats->pause_medie_giorno,
        stats->pause_totali
    );

    fflush(f);
    fclose(f);
}

void print_stats(int giorno, DayStats* stats) {
    printf("\n======== STATISTICHE GIORNO %d ========\n", giorno);
    printf("[* Utenti serviti totali:                  %d\n", stats->utenti_serviti_tot);
    printf("[* Utenti serviti nel giorno:              %d\n", stats->utenti_serviti_giorno);
    printf("[* Utenti serviti in media al giorno:      %.2f\n", stats->utenti_serviti_media);
    printf("[* Servizi erogati totali:                 %d\n", stats->servizi_erogati_tot);
    printf("[* Servizi non erogati totali:             %d\n", stats->servizi_non_erogati_tot);
    printf("[* Servizi erogati media/giorno:           %.2f\n", stats->servizi_erogati_media);
    printf("[* Servizi non erogati media/giorno:       %.2f\n", stats->servizi_non_erogati_media);
    printf("[* Tempo medio attesa (simulazione):       %.2fs\n", stats->tempo_attesa_medio_totale);
    printf("[* Tempo medio attesa (giorno):            %.2fs\n", stats->tempo_attesa_medio_giorno);
    printf("[* Tempo medio erogazione (simulazione):   %.2fs\n", stats->tempo_erogazione_medio_totale);
    printf("[* Tempo medio erogazione (giorno):        %.2fs\n", stats->tempo_erogazione_medio_giorno);
    printf("[* Operatori attivi nel giorno:            %d\n", stats->operatori_attivi_giorno);
    printf("[* Operatori attivi nella simulazione:     %d\n", stats->operatori_attivi_tot);
    printf("[* Pause medie nel giorno:                 %.2f\n", stats->pause_medie_giorno);
    printf("[* Pause totali:                           %d\n\n", stats->pause_totali);
}
