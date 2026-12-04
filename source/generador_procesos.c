#include "generador_procesos.h"
#include "configuracion.h"

#include "cola_procesos.h"

#include <pthread.h>
#include <stdio.h>

int process_generator_function()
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
            pthread_mutex_lock(process_queue->mutex);
            addRandomNode(&process_queue->head);
            pthread_mutex_unlock(process_queue->mutex);
            printf("Proceso generado en tick %d\n", last_tick);
        }
    }
    return 0;
}

int spawnProcessGenerator(pthread_t *pgen_thread)
{
    return pthread_create(pgen_thread, NULL, (void *)process_generator_function, NULL);
}
