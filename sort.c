#include <stddef.h>
#include "sort.h"

static void swap_int(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selection_sort(Queue *queue) {
    if (queue == NULL || queue->head == NULL) {
        return;
    }

    for (Node *current = queue->head;
         current->next != NULL;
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
            swap_int(&current->value, &min->value);
        }
    }
}

void selection_sort_array(int a[], int n) {
    if (a == NULL || n < 2) {
        return;
    }

    for (int i = 0; i < n - 1; ++i) {
        int min = i;

        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[min]) {
                min = j;
            }
        }

        if (min != i) {
            swap_int(&a[i], &a[min]);
        }
    }
}

static void quick_sort_range(int a[], int left, int right) {
    int i = left;
    int j = right;
    int pivot = a[left + (right - left) / 2];

    while (i <= j) {
        while (a[i] < pivot) {
            ++i;
        }
        while (a[j] > pivot) {
            --j;
        }
        if (i <= j) {
            if (i != j) {
                swap_int(&a[i], &a[j]);
            }
            ++i;
            --j;
        }
    }

    if (left < j) {
        quick_sort_range(a, left, j);
    }
    if (i < right) {
        quick_sort_range(a, i, right);
    }
}

void quick_sort(int a[], int n) {
    if (a == NULL || n < 2) {
        return;
    }

    quick_sort_range(a, 0, n - 1);
}
