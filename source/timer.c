#include "timer.h"

#include "configuracion.h"
#include <stdio.h>

int spawnTimer(pthread_t *timer_thread, clock_timer_args_t *args)
{
    return pthread_create(timer_thread, NULL, (void *)timer_function, args);
}

int timer_function(clock_timer_args_t *args)
{
    int last_clock = 0;
    int tick = 0;
    while (1)
    {
        pthread_mutex_lock(args->mutex);
        while (!args->clock_finished && args->clock == last_clock)
        {
            pthread_cond_wait(args->condition, args->mutex);
        }

        while (last_clock < args->clock)
        {
            last_clock++;
            if (last_clock % ticks_per_clock == 0)
            {
                pthread_mutex_lock(simulation_state->mutex);
                simulation_state->ticks++;
                tick = simulation_state->ticks;
                printf("------------------------------------\n");
                printf("Tick %d \n", tick);
                pthread_cond_broadcast(simulation_state->condition);
                pthread_mutex_unlock(simulation_state->mutex);
            }
        }

        int finished = args->clock_finished;
        pthread_mutex_unlock(args->mutex);

        if (finished)
        {
            pthread_mutex_lock(simulation_state->mutex);
            simulation_state->running = 0;
            pthread_cond_broadcast(simulation_state->condition);
            pthread_mutex_unlock(simulation_state->mutex);
            break;
        }
    }
    return 0;
}
