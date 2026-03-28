#include "deque.h"

//  DEQUE FUNCTIONS

struct node* node_create(int data) {
    struct node* new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) return NULL;

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = NULL;

    return new_node;
}

deque* deque_init(void) {
    deque* d = malloc(sizeof(*d));
    if (!d) return NULL;
    d->front = NULL;
    d->back = NULL;
    return d;
}

void deque_free(deque *d) {
    if (d == NULL) return;

    struct node* node;
    while (d->front != NULL) {
        node = d->front;
        d->front = d->front->next;
        free(node);
    }
    free(d);
}

int deque_push_front(deque *d, int data) {
    if (!d) return 1;

    struct node* node = node_create(data);
    if (!node) return 1;

    if (d->front == NULL) {
        d->front = d->back = node;
        return 0;
    }
    d->front->prev = node;
    node->next = d->front;
    d->front = node;
    return 0;
}

int deque_push_back(deque *d, int data) {
    if (!d) return 1;

    struct node* node = node_create(data);
    if (!node) return 1;

    if (d->back == NULL) {
        d->front = d->back = node;
        return 0;
    }
    d->back->next = node;
    node->prev = d->back;
    d->back = node;
    return 0;
}

int deque_pop_front(deque *d, int *data) {
    if (d == NULL || d->front == NULL) return 1;

    struct node *node = d->front;

    if (data) *data = node->data;
    if (d->front == d->back) {
        d->back = d->front = NULL;
    } else {
        d->front = node->next;
        d->front->prev = NULL;
    }
    free(node);
    return 0;
}

int deque_pop_back(deque *d, int *data) {
    if (d == NULL || d->back == NULL) return 1;

    struct node *node = d->back;

    if (data) *data = node->data;
    if (d->back == d->front) {
        d->back = d->front = NULL;
    } else {
        d->back = node->prev;
        d->back->next = NULL;
    }
    free(node);
    return 0;
}

int deque_is_empty(deque *d) {
    return d == NULL || d->front == NULL;
}

deque* deque_copy(const deque* d) {
    if (d == NULL) return NULL;
    deque *new_d = deque_init();
    if (new_d == NULL) return NULL;

    struct node* curr = d->front;
    while (curr != NULL) {
        if (deque_push_back(new_d, curr->data) != 0) {
            deque_free(new_d);
            return NULL;
        }
        curr = curr->next;
    }
    return new_d;
}

void deque_print(const deque* d) {
    if (d == NULL || d->front == NULL) {
        printf("empty");
        return;
    }

    struct node* curr = d->front;
    printf("[");
    while (curr != NULL) {
        printf("%d", curr->data);
        if (curr->next != NULL) printf(", ");
        curr = curr->next;
    }
    printf("]");
}
