#ifndef FILE_IO_H
#define FILE_IO_H

#include "queue.h"

int read_line(char *buffer, int size);
int parse_queue_from_line(const char *line, Queue *queue);
int save_queue_to_file(const char *filename,
                       const char *mode,
                       const char *label,
                       const Queue *queue);
int print_file(const char *filename);

#endif