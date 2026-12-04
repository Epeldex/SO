#ifndef TIMER_H
#define TIMER_H

#include "estructuras.h"

int spawnTimer(pthread_t *timer_thread, clock_timer_args_t *args);
int timer_function(clock_timer_args_t *args);

#endif
