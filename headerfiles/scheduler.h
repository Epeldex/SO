#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "estructuras.h"

int spawnScheduler(pthread_t *scheduler_thread);
int scheduler_function();

#endif
