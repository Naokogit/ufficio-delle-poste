#ifndef DIRECTOR_H
#define DIRECTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>

#include "../lib/services.h"
#include "../lib/ipc.h"
#include "../lib/utils/path_utils.c"
#include "../statistics/statistics.c"



#endif // DIRECTOR_H