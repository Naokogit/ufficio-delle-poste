#include "config.h"
#include "../lib/shared.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int load_config(const char *filename, Config *conf) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Impossibile aprire il file di configurazione");
        return -1;
    }

    char line[512];
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#' || strlen(line) <= 1)
            continue; 

        char *key = strtok(line, "=");
        char *value = strtok(NULL, "\n");

        if (!key || !value) continue;


        key = strtok(key, " \t");
        value = strtok(value, " \t");

        if (strcmp(key, "SIM_DURATION") == 0)
            conf->sim_duration = atoi(value);
        else if (strcmp(key, "NANOSEC_PER_MINUTE") == 0)
            conf->nanosec_per_minute = atoi(value);
        else if (strcmp(key, "NOF_WORKER_SEATS") == 0)
            conf->nof_workers_seats = atoi(value);
        else if (strcmp(key, "NOF_WORKERS") == 0)
            conf->nof_workers = atoi(value);
        else if (strcmp(key, "NOF_USERS") == 0)
            conf->nof_users = atoi(value);
        else if (strcmp(key, "NOF_EXTRA_USERS") == 0)
            conf->nof_extra_users = atoi(value);
        else if (strcmp(key, "P_SERV_MIN") == 0)
            conf->p_serv_min = atof(value);
        else if (strcmp(key, "P_SERV_MAX") == 0)
            conf->p_serv_max = atof(value);
        else if (strcmp(key, "NOF_PAUSE") == 0)
            conf->nof_pause = atoi(value);
        else if (strcmp(key, "EXPLODE_THRESHOLD") == 0)
            conf->explode_threshold = atoi(value);
        else if (strcmp(key, "N_REQUESTS") == 0)
            conf->n_request = atoi(value);
    }

    fclose(file);
    return 0;
}
int total_processes(Config *config) {
    return config->nof_users + config->nof_workers;
}

Config load_configuration_or_exit(const char* exe_dir, char* argv[]) {
    char config_path[CONFIG_PATH_MAX];
    snprintf(config_path, sizeof(config_path), "%s/../%s", exe_dir, argv[1]);

    Config config;
    if (load_config(config_path, &config) != 0) {
        fprintf(stderr, "[DIRETTORE] Errore caricamento configurazione.\n");
        exit(EXIT_FAILURE);
    }

    validate_configuration_or_exit(&config);
    strcpy(config.config_path, config_path);

    return config;
}

void validate_configuration_or_exit(const Config* config) {
    if (config->nof_users > MAX_USERS) {
        fprintf(stderr, "[CONFIG ERROR] Numero utenti troppo alto: %d (max %d)\n", config->nof_users, MAX_USERS);
        exit(EXIT_FAILURE);
    }
    if (config->nof_extra_users > MAX_USERS) {
        fprintf(stderr, "[CONFIG ERROR] Numero extra utenti troppo alto: %d (max %d)\n", config->nof_extra_users, MAX_USERS);
        exit(EXIT_FAILURE);
    }
    if (config->nof_workers > MAX_WORKERS) {
        fprintf(stderr, "[CONFIG ERROR] Numero workers troppo alto: %d (max %d)\n", config->nof_workers, MAX_WORKERS);
        exit(EXIT_FAILURE);
    }
    if (config->nof_workers_seats > MAX_SPORTELLI) {
        fprintf(stderr, "[CONFIG ERROR] Numero sportelli troppo alto: %d (max %d)\n", config->nof_workers_seats, MAX_SPORTELLI);
        exit(EXIT_FAILURE);
    }
}
