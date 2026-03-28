#include <stdio.h>
#include <stdlib.h>
#include "manager.h"


void print_menu(void) {
    printf("\n+----------------------------------------+\n");
    printf("|        QUEUE MANAGEMENT SYSTEM         |\n");
    printf("+----------------------------------------+\n");
    printf("| 1  - Create new empty queue            |\n");
    printf("| 2  - Create copy of existing queue     |\n");
    printf("| 3  - Select queue for operations       |\n");
    printf("| 4  - Show all queues                   |\n");
    printf("| 5  - Show specific queue               |\n");
    printf("| 0  - Exit                              |\n");
    printf("+----------------------------------------+\n");
    printf("Select action: ");
}

void print_queue_ops_menu(int queue_id) {
    printf("\n+----------------------------------------+\n");
    printf("|     OPERATIONS WITH QUEUE #%d           |\n", queue_id);
    printf("+----------------------------------------+\n");
    printf("| 1  - Add element to front              |\n");
    printf("| 2  - Add element to back               |\n");
    printf("| 3  - Remove from front                 |\n");
    printf("| 4  - Remove from back                  |\n");
    printf("| 5  - Show queue                        |\n");
    printf("| 6  - Check if empty                    |\n");
    printf("| 0  - Return to main menu               |\n");
    printf("+----------------------------------------+\n");
    printf("Select operation: ");
}

void handle_queue_operations(QueueManager* m, int queue_id) {
    deque* d = manager_get_queue(m, queue_id);
    if (!d) {
        printf("Error: queue #%d does not exist\n", queue_id);
        return;
    }

    int choice, value;

    do {
        print_queue_ops_menu(queue_id);
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter value (integer): ");
                scanf("%d", &value);
                if (deque_push_front(d, value) == 0) {
                    printf("Added %d to front of queue #%d\n", value, queue_id);
                } else {
                    printf("Error adding element\n");
                }
                break;

            case 2:
                printf("Enter value (integer): ");
                scanf("%d", &value);
                if (deque_push_back(d, value) == 0) {
                    printf("Added %d to back of queue #%d\n", value, queue_id);
                } else {
                    printf("Error adding element\n");
                }
                break;

            case 3:
                if (deque_pop_front(d, &value) == 0) {
                    printf("Removed %d from front of queue #%d\n", value, queue_id);
                } else {
                    printf("Queue #%d is empty, cannot remove\n", queue_id);
                }
                break;

            case 4:
                if (deque_pop_back(d, &value) == 0) {
                    printf("Removed %d from back of queue #%d\n", value, queue_id);
                } else {
                    printf("Queue #%d is empty, cannot remove\n", queue_id);
                }
                break;

            case 5:
                printf("Queue #%d: ", queue_id);
                deque_print(d);
                printf("\n");
                break;

            case 6:
                if (deque_is_empty(d)) {
                    printf("Queue #%d is empty\n", queue_id);
                } else {
                    printf("Queue #%d is not empty\n", queue_id);
                }
                break;

            case 0:
                printf("Returning to main menu\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

        if (choice != 0) {
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
        }

    } while (choice != 0);
}

// ========== MAIN FUNCTION ==========

int main(void) {
    QueueManager* manager = manager_init();
    if (!manager) {
        printf("Error initializing queue manager\n");
        return 1;
    }

    int choice, source_index;

    printf("\n=== WELCOME TO QUEUE MANAGEMENT SYSTEM ===\n");

    do {
        print_menu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                if (manager_create_empty(manager) == 0) {
                    printf("Empty queue created\n");
                } else {
                    printf("Error creating queue\n");
                }
                break;

            case 2:
                if (manager->count == 0) {
                    printf("No existing queues to copy\n");
                    break;
                }
                printf("Enter queue number to copy (0..%d): ", manager->count - 1);
                scanf("%d", &source_index);
                manager_create_copy(manager, source_index);
                break;

            case 3:
                if (manager->count == 0) {
                    printf("No queues created. Please create a queue first.\n");
                    break;
                }
                printf("Enter queue number (0..%d): ", manager->count - 1);
                scanf("%d", &source_index);
                if (source_index >= 0 && source_index < manager->count) {
                    handle_queue_operations(manager, source_index);
                } else {
                    printf("Invalid queue number\n");
                }
                break;

            case 4:
                manager_print_all(manager);
                break;

            case 5:
                if (manager->count == 0) {
                    printf("No queues created\n");
                    break;
                }
                printf("Enter queue number (0..%d): ", manager->count - 1);
                scanf("%d", &source_index);
                manager_print_queue(manager, source_index);
                break;

            case 0:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

        if (choice != 0) {
            printf("\n");
        }

    } while (choice != 0);

    manager_free(manager);
    printf("Program terminated. Memory freed.\n");

    return 0;
}
