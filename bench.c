#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sort.h"

#define QUICK_REPEATS 100

static int *load_array(const char *path, int n) {
    if (path == NULL || n <= 0) {
        return NULL;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return NULL;
    }

    int *a = malloc((size_t)n * sizeof(int));
    if (a == NULL) {
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < n; ++i) {
        if (fscanf(file, "%d", &a[i]) != 1) {
            free(a);
            fclose(file);
            return NULL;
        }
    }

    fclose(file);
    return a;
}

int main(void) {
    const int sizes[] = {10000, 20000, 30000, 40000, 50000, 60000};
    const int count = (int)(sizeof(sizes) / sizeof(sizes[0]));

    FILE *csv = fopen("results.csv", "w");
    if (csv == NULL) {
        fprintf(stderr, "Не удалось открыть results.csv\n");
        return 1;
    }

    printf("n,selection_ms,quick_ms\n");
    fprintf(csv, "n,selection_ms,quick_ms\n");

    for (int i = 0; i < count; ++i) {
        int n = sizes[i];
        char path[64];
        snprintf(path, sizeof(path), "test_data/data_%d.txt", n);

        int *data = load_array(path, n);
        if (data == NULL) {
            fprintf(stderr, "Не удалось прочитать %s\n", path);
            fclose(csv);
            return 1;
        }

        int *batch = malloc((size_t)n * QUICK_REPEATS * sizeof(int));
        if (batch == NULL) {
            free(data);
            fclose(csv);
            fprintf(stderr, "Ошибка выделения памяти\n");
            return 1;
        }

        for (int r = 0; r < QUICK_REPEATS; ++r) {
            memcpy(batch + (size_t)r * (size_t)n, data, (size_t)n * sizeof(int));
        }

        clock_t start = clock();
        for (int r = 0; r < QUICK_REPEATS; ++r) {
            quick_sort(batch + (size_t)r * (size_t)n, n);
        }
        clock_t end = clock();
        double qk_ms = (double)(end - start) * 1000.0 / (double)CLOCKS_PER_SEC / QUICK_REPEATS;

        start = clock();
        selection_sort_array(data, n);
        end = clock();
        double sel_ms = (double)(end - start) * 1000.0 / (double)CLOCKS_PER_SEC;

        printf("%d,%.3f,%.3f\n", n, sel_ms, qk_ms);
        fprintf(csv, "%d,%.3f,%.3f\n", n, sel_ms, qk_ms);

        free(data);
        free(batch);
    }

    if (fclose(csv) == EOF) {
        fprintf(stderr, "Ошибка закрытия results.csv\n");
        return 1;
    }

    puts("Готово: результаты записаны в results.csv");
    return 0;
}