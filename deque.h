#ifndef DEQUE_H
#define DEQUE_H

#include <stdio.h>
#include <stdlib.h>

// STRUCTURES

struct node {
    int data;
    struct node *next, *prev;
};

struct deque {
    struct node *front, *back;
};

typedef struct deque deque;

// DEQUE FUNCTIONS

// Create a new node
struct node* node_create(int data);

// Initialize a new deque
deque* deque_init(void);

// Free deque memory
void deque_free(deque *d);

// Add element to front
int deque_push_front(deque *d, int data);

// Add element to back
int deque_push_back(deque *d, int data);

// Remove element from front
int deque_pop_front(deque *d, int *data);

// Remove element from back
int deque_pop_back(deque *d, int *data);

// Check if deque is empty
int deque_is_empty(deque *d);

// Copy deque
deque* deque_copy(const deque* d);

// Print deque
void deque_print(const deque* d);

#endif // DEQUE_H
