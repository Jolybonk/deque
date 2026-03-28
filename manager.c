#include "manager.h"

//  MANAGER FUNCTIONS

QueueManager* manager_init(void) {
    QueueManager* m = malloc(sizeof(QueueManager));
    if (!m) return NULL;

    m->capacity = 10;
    m->count = 0;
    m->queues = malloc(sizeof(deque*) * m->capacity);
    if (!m->queues) {
        free(m);
        return NULL;
    }

    return m;
}

void manager_free(QueueManager* m) {
    if (!m) return;

    for (int i = 0; i < m->count; i++) {
        if (m->queues[i]) {
            deque_free(m->queues[i]);
        }
    }
    free(m->queues);
    free(m);
}

int manager_add_queue(QueueManager* m, deque* d) {
    if (!m || !d) return 1;

    if (m->count >= m->capacity) {
        m->capacity *= 2;
        deque** new_queues = realloc(m->queues, sizeof(deque*) * m->capacity);
        if (!new_queues) return 1;
        m->queues = new_queues;
    }

    m->queues[m->count] = d;
    m->count++;
    return 0;
}

deque* manager_get_queue(QueueManager* m, int index) {
    if (!m || index < 0 || index >= m->count) return NULL;
    return m->queues[index];
}

int manager_create_empty(QueueManager* m) {
    deque* d = deque_init();
    if (!d) return 1;

    if (manager_add_queue(m, d) != 0) {
        deque_free(d);
        return 1;
    }

    printf("Created queue #%d (empty)\n", m->count - 1);
    return 0;
}

int manager_create_copy(QueueManager* m, int source_index) {
    if (source_index < 0 || source_index >= m->count) {
        printf("Error: queue #%d does not exist\n", source_index);
        return 1;
    }

    deque* source = m->queues[source_index];
    deque* new_d = deque_copy(source);
    if (!new_d) {
        printf("Error: failed to copy queue\n");
        return 1;
    }

    if (manager_add_queue(m, new_d) != 0) {
        deque_free(new_d);
        return 1;
    }

    printf("Created queue #%d as copy of queue #%d\n", m->count - 1, source_index);
    return 0;
}

void manager_print_all(QueueManager* m) {
    if (!m || m->count == 0) {
        printf("No queues created\n");
        return;
    }

    printf("\n=== ALL QUEUES ===\n");
    for (int i = 0; i < m->count; i++) {
        printf("Queue #%d: ", i);
        deque_print(m->queues[i]);
        printf("\n");
    }
    printf("==================\n\n");
}

void manager_print_queue(QueueManager* m, int index) {
    deque* d = manager_get_queue(m, index);
    if (!d) {
        printf("Queue #%d does not exist\n", index);
        return;
    }

    printf("Queue #%d: ", index);
    deque_print(d);
    printf("\n");
}
