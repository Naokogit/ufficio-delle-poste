#ifndef STATISTICS_H
#define STATISTICS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../lib/shared.h"

void compute_day_stats(DayStats* stats, SimState* state, Config* config, int giorno);
void write_stats_to_csv(const char* filename, int giorno, DayStats* stats);
void print_stats(int giorno, DayStats* stats);

#endif // STATISTICS_H