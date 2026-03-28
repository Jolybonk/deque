#ifndef MANAGER_H
#define MANAGER_H

#include "deque.h"

//  MANAGER STRUCTURE

typedef struct {
    deque** queues;
    int count;
    int capacity;
} QueueManager;

//  MANAGER FUNCTIONS

// Initialize manager
QueueManager* manager_init(void);

// Free manager memory
void manager_free(QueueManager* m);

// Add queue to manager
int manager_add_queue(QueueManager* m, deque* d);

// Get queue by index
deque* manager_get_queue(QueueManager* m, int index);

// Create new empty queue
int manager_create_empty(QueueManager* m);

// Create copy of existing queue
int manager_create_copy(QueueManager* m, int source_index);

// Print all queues
void manager_print_all(QueueManager* m);

// Print specific queue
void manager_print_queue(QueueManager* m, int index);

#endif // MANAGER_H
