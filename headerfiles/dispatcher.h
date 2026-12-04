#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "estructuras.h"
#include "configuracion.h"

int spawnDispatcher(pthread_t *dispatcher_thread);
int dispatcher_function();
int execute_process(PCB_t **processQueue);

#endif
