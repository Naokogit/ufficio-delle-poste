#include "supplier_conditions.h"

bool is_sportello_compatible(Sportello* sportello, int servizio_id) {
    return sportello->servizio_id == servizio_id;
}

bool is_sportello_available(Sportello* sportello) {
    return sportello->occupato != -1 && sportello->cliente_pid == -1;
}
