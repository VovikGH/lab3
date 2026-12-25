#include <stddef.h>
#include "sort.h"

void selection_sort(Queue *queue) {
    for (Node *current = queue->head;
         current != NULL;
         current = current->next) {

        Node *min = current;

        for (Node *next = current->next;
             next != NULL;
             next = next->next) {

            if (next->value < min->value) {
                min = next;
            }
        }

        if (min != current) {
            int temp = current->value;
            current->value = min->value;
            min->value = temp;
        }
    }
}