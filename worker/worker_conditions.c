#include "worker_conditions.h"
#include <stdio.h>


bool is_client_present(SimState* state, int sportello_index) {
    return state->sportelli[sportello_index].cliente_pid != -1;
}

bool can_take_break(SimState* state, int sportello_index, time_t now, time_t last_break_check) {
    return (now - last_break_check >= 3) &&
           (state->sportelli[sportello_index].cliente_pid == -1);
}