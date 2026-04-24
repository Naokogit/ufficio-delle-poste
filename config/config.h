#ifndef CONFIG_H
#define CONFIG_H

#define CONFIG_PATH_MAX 1024

typedef struct{
    int sim_duration;
    int nanosec_per_minute;
    int nof_workers_seats;
    int nof_workers;
    int nof_users;
    int nof_extra_users;
    int nof_pause;
    float p_serv_min;
    float p_serv_max;
    int explode_threshold;
    int n_request;
    char config_path[CONFIG_PATH_MAX];
} Config;


int total_processes(Config *config);
int load_config(const char *filename, Config *config);
Config load_configuration_or_exit(const char* exe_dir, char* argv[]);
void validate_configuration_or_exit(const Config* config);
#endif // CONFIG_H