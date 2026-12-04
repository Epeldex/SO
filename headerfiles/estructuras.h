#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <pthread.h>

typedef struct Machine
{
    int ncpu;
    int ncore;
    int nthreads;
} Machine;

typedef struct PCB_t
{
    struct PCB_t *prev;
    int pid;
    double lifetime;
    struct PCB_t *next;
} PCB_t;

typedef struct
{
    pthread_mutex_t *mutex;
    pthread_cond_t *condition;
    int clock;
    int clock_finished;
} clock_timer_args_t;

typedef struct
{
    pthread_mutex_t *mutex;
    pthread_cond_t *condition;
    int ticks;
    int running;
} simulation_state_t;

typedef struct
{
    pthread_mutex_t *mutex;
    pthread_cond_t *condition;
    int inUse;
    PCB_t *head;
} queue_t;

#endif
