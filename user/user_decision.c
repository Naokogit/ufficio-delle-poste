#include "user_decision.h"


// Genera un numero float casuale nell'intervallo [min, max]
float get_random_probability(float min, float max) {
    return min + (rand() / (float)RAND_MAX) * (max - min);
}
/* 
* Funzione decision_maker:
 * Decide se l'utente va in posta in un dato giorno.
 * Usa una probabilità 'p_serv' che si modifica ad ogni giorno di +/- delta,
 * con valori minimi e massimi p_min e p_max per evitare valori fuori range.
 * Se il valore casuale roll supera la probabilità attuale *p_serv,
 * allora va in posta (ritorna 1) e aumenta p_serv,
 * altrimenti resta a casa (ritorna 0) e diminuisce p_serv.
 */
int decision_maker(int day, float *p_serv, float p_min, float p_max, float delta) {
    float roll = get_random_probability(0.0f, 1.0f);
    if (roll > *p_serv) {
        *p_serv += delta;
        if (*p_serv < p_min) 
            *p_serv = p_min;
        return 1; // va in posta
    } else {
        *p_serv -= delta;
        if (*p_serv > p_max) 
            *p_serv = p_max;
        return 0; // resta a casa
    }
}
 

int should_user_go_to_poste(int day, float* p_serv, float delta, const Config* config) {
    return decision_maker(day, p_serv, config->p_serv_min, config->p_serv_max, delta);
}
