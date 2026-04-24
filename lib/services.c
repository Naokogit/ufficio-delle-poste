#include "services.h"

/*
 * Funzione get_time_offset:
 * Calcola un tempo variato casualmente intorno al valore base t.
 * L'offset è compreso tra -50% e +50% del tempo originale.
 * Utile per simulare variabilità nella durata del servizio.
 */
int get_time_offset(int t) {
    return (int)(t * (1 + (((rand() % 101) - 50) / 100.0)));
}

Service* init_services() {
    static Service services[NUM_SERVICES] = {
        {"Invio e ritiro pacchi", 10},                  // Tempo base: 10 minuti
        {"Invio e ritiro lettere e raccomandate", 8},   // Tempo base: 8 minuti
        {"Prelievi e versamenti Bancoposta", 6},        // Tempo base: 6 minuti
        {"Pagamento bollettini postali", 8},            // Tempo base: 8 minuti
        {"Acquisto prodotti finanziari", 20},           // Tempo base: 20 minuti
        {"Acquisto orologi e braccialetti", 20}         // Tempo base: 20 minuti
    };

    // Applica la variazione casuale su ciascun tempo di servizio
    for (int i = 0; i < NUM_SERVICES; i++) {
        services[i].time = get_time_offset(services[i].time);
    }

    return services;
}