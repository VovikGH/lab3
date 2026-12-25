#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_io.h"

int read_line(char *buffer, int size) {
    if (buffer == NULL || size < 2) {
        return -1;
    }

    if (fgets(buffer, size, stdin) == NULL) {
        return -1;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[--len] = '\0';
        if (len > 0 && buffer[len - 1] == '\r') {
            buffer[len - 1] = '\0';
        }
        return 1;
    }

    if (feof(stdin)) {
        if (len > 0 && buffer[len - 1] == '\r') {
            buffer[len - 1] = '\0';
        }
        return 1;
    }

    int ch = getchar();
    if (ch == EOF && feof(stdin)) {
        return 1;
    }

    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }

    return 0;
}

int parse_queue_from_line(const char *line, Queue *queue) {
    if (line == NULL || queue == NULL) {
        return 0;
    }

    queue_clear(queue);

    const char *p = line;
    int count = 0;

    while (*p != '\0') {
        while (isspace((unsigned char)*p)) {
            ++p;
        }

        if (*p == '\0') {
            break;
        }

        char *end = NULL;
        long long value = strtoll(p, &end, 10);

        if (end == p ||
            (*end != '\0' && !isspace((unsigned char)*end)) ||
            value < INT_MIN ||
            value > INT_MAX) {
            queue_clear(queue);
            return 0;
        }

        if (!enqueue(queue, (int)value)) {
            queue_clear(queue);
            return 0;
        }

        ++count;
        p = end;
    }

    return count > 0;
}

int save_queue_to_file(const char *filename,
                       const char *mode,
                       const char *label,
                       const Queue *queue) {
    if (filename == NULL || mode == NULL || label == NULL || queue == NULL) {
        return 0;
    }

    FILE *file = fopen(filename, mode);
    if (file == NULL) {
        return 0;
    }

    int ok = 1;

    if (fprintf(file, "%s", label) < 0) {
        ok = 0;
    }

    for (const Node *current = queue->head;
         ok && current != NULL;
         current = current->next) {
        if (fprintf(file, " %d", current->value) < 0) {
            ok = 0;
        }
    }

    if (ok && fputc('\n', file) == EOF) {
        ok = 0;
    }

    if (fclose(file) == EOF) {
        ok = 0;
    }

    return ok;
}

int print_file(const char *filename) {
    if (filename == NULL) {
        return 0;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    int ch;
    int ok = 1;

    while ((ch = fgetc(file)) != EOF) {
        if (fputc(ch, stdout) == EOF) {
            ok = 0;
            break;
        }
    }

    if (ferror(file) || fflush(stdout) == EOF) {
        ok = 0;
    }

    if (fclose(file) == EOF) {
        ok = 0;
    }

    return ok;
}