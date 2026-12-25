#ifndef QUEUE_H
#define QUEUE_H

typedef struct node {
    int value;
    struct node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} Queue;

int  enqueue(Queue *queue, int value);
int  dequeue(Queue *queue, int *out);
void queue_clear(Queue *queue);

#endif
