#ifndef RELOJ_H
#define RELOJ_H

#include "estructuras.h"



int clock_function(clock_timer_args_t *clock_mutex);
int spawnClock(pthread_t *clock_thread, clock_timer_args_t *clock_mutex);

#endif
