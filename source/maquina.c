#include "maquina.h"

#include "configuracion.h"
#include "dispatcher.h"
#include "generador_procesos.h"
#include "reloj.h"
#include "scheduler.h"
#include "timer.h"

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

simulation_state_t *simulation_state = NULL;
queue_t *process_queue = NULL;

int spawnMachine(PCB_t **processQueue)
{
    pthread_t clock_thread, timer_thread, pgen_thread, scheduler_thread, dispatcher_thread;

    pthread_mutex_t timer_clock_mutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_t simulation_mutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;

    pthread_cond_t clock_timer_condition = PTHREAD_COND_INITIALIZER;
    pthread_cond_t simulation_condition = PTHREAD_COND_INITIALIZER;
    pthread_cond_t queue_condition = PTHREAD_COND_INITIALIZER;

    clock_timer_args_t clock_timer_mutex_block = {&timer_clock_mutex, &clock_timer_condition, 0, 0};
    simulation_state->mutex = &simulation_mutex;
    simulation_state->condition = &simulation_condition;
    simulation_state->ticks = 0;
    simulation_state->running = 1;

    process_queue = malloc(sizeof(queue_t));
    process_queue->condition = &queue_condition;
    process_queue->mutex = &queue_mutex;
    process_queue->head = *processQueue;
    process_queue->inUse = 0;

    printf("Spawning machine with %d CPUs, %d cores, and %d threads.\n", machine.ncpu, machine.ncore, machine.nthreads);

    if (spawnClock(&clock_thread, &clock_timer_mutex_block) != 0)
    {
        fprintf(stderr, "Error creating clock thread\n ");
        return 1;
    }

    if (spawnTimer(&timer_thread, &clock_timer_mutex_block) != 0)
    {
        fprintf(stderr, "Error creating timer thread\n");
        return 1;
    }

    if (spawnProcessGenerator(&pgen_thread) != 0)
    {
        fprintf(stderr, "Error creating process generator thread\n");
        return 1;
    }

    if (spawnScheduler(&scheduler_thread) != 0)
    {
        fprintf(stderr, "Error creating scheduler thread\n");
        return 1;
    }
    if (spawnDispatcher(&dispatcher_thread) != 0)
    {
        fprintf(stderr, "Error creating dispatcher thread\n");
        return 1;
    }

    pthread_join(clock_thread, NULL);
    pthread_join(timer_thread, NULL);
    pthread_join(pgen_thread, NULL);
    pthread_join(scheduler_thread, NULL);
    pthread_join(dispatcher_thread, NULL);

    return 0;
}
