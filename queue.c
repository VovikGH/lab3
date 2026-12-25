#include <stdlib.h>
#include "queue.h"

int enqueue(Queue *queue, int value) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        return 0;
    }

    node->value = value;
    node->next = NULL;

    if (queue->tail == NULL) {
        queue->head = node;
    } else {
        queue->tail->next = node;
    }

    queue->tail = node;

    return 1;
}

int dequeue(Queue *queue, int *out) {
    if (queue->head == NULL) {
        return 0;
    }

    Node *old = queue->head;

    *out = old->value;
    queue->head = old->next;

    if (queue->head == NULL) {
        queue->tail = NULL;
    }

    free(old);

    return 1;
}

void queue_clear(Queue *queue) {
    int value;

    while (dequeue(queue, &value)) {}
}

