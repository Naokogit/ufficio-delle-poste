#ifndef SUPPLIER_CONDITIONS_H
#define SUPPLIER_CONDITIONS_H

#include <stdbool.h>
#include "../lib/ipc.h"

bool is_sportello_compatible(Sportello* sportello, int servizio_id);
bool is_sportello_available(Sportello* sportello);

#endif // SUPPLIER_CONDITIONS_H