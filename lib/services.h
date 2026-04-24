#ifndef SERVICES_H
#define SERVICES_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SERVICES 6  // Numero totale dei servizi disponibili

typedef struct {
    char* type;
    int time;
} Service;


int get_time_offset(int t);
Service* init_services();

#endif