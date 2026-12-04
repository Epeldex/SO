#include "dispatcher.h"
#include "configuracion.h"

#include "cola_procesos.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int spawnDispatcher(pthread_t *dispatcher_thread)
{
    return pthread_create(dispatcher_thread, NULL, (void *)dispatcher_function, NULL);
}

int dispatcher_function()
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
            execute_process(&process_queue->head);
            pthread_mutex_unlock(process_queue->mutex);
            printf("Dispatcher activado en tick %d\n", last_tick);
        }
    }
    return 0;
}

int execute_process(PCB_t **processQueue)
{
    PCB_t *node = dequeue(processQueue);
    if (node != NULL)
    {
        printf("Executing process with PID: %d and lifetime: %lf\n", node->pid, node->lifetime);
        free(node);
    }
    else
    {
        printf("No process to execute.\n");
    }
    return 0;
}
