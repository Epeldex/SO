#include "reloj.h"

#include "configuracion.h"

#include <stdio.h>
#include <unistd.h>

int clock_function(clock_timer_args_t *args)
{
    double clock_interval = 1.0 / clockFreq;

    printf("Clock started with frequency: %d Hz\n", clockFreq);

    while (args->clock < duration)
    {
        pthread_mutex_lock(args->mutex);
        printf("Clock %d \n", args->clock);

        args->clock++;
        pthread_cond_signal(args->condition);

        pthread_mutex_unlock(args->mutex);
        sleep(clock_interval);
    }

    pthread_mutex_lock(args->mutex);
    args->clock_finished = 1;
    pthread_cond_broadcast(args->condition);
    pthread_mutex_unlock(args->mutex);

    return 0;
}

int spawnClock(pthread_t *clock_thread, clock_timer_args_t *args)
{
    return pthread_create(clock_thread, NULL, (void *)clock_function, args);
}
