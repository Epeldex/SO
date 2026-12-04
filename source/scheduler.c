#include "scheduler.h"
#include "configuracion.h"

#include <pthread.h>
#include <stdio.h>

int spawnScheduler(pthread_t *scheduler_thread)
{
    return pthread_create(scheduler_thread, NULL, (void *)scheduler_function, NULL);
}

int scheduler_function()
{
    int last_tick = 0;
    while (1)
    {
        pthread_mutex_lock(simulation_state->mutex);
        while (simulation_state->running && simulation_state->ticks == last_tick)
        {
            pthread_cond_wait(simulation_state->condition, simulation_state->mutex);
        }
        int running = simulation_state->running;
        int current_tick = simulation_state->ticks;
        pthread_mutex_unlock(simulation_state->mutex);

        if (!running)
        {
            break;
        }

        while (last_tick < current_tick)
        {
            last_tick++;
            printf("Scheduled en tick %d\n", last_tick);
            // Aqui iria la logica del planificador
        }
    }
    return 0;
}
