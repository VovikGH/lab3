#include <stdio.h>
#include <string.h>
#include "queue.h"
#include "sort.h"
#include "file_io.h"

#define DEFAULT_FILE "result.txt"
#define LINE_BUF_SIZE 4096
#define ANSWER_BUF_SIZE 16

int main(int argc, char *argv[]) {
    if (argc > 1) {
        if (argc == 3 && strcmp(argv[1], "--file") == 0) {
            if (!print_file(argv[2])) {
                fprintf(stderr, "Не удалось прочитать файл '%s'.\n", argv[2]);
                return 1;
            }
            return 0;
        }

        fprintf(stderr, "Использование:\n");
        fprintf(stderr, "  %s\n", argv[0]);
        fprintf(stderr, "  %s --file <имя_файла>\n", argv[0]);
        return 1;
    }

    Queue queue = {0};
    char line[LINE_BUF_SIZE];
    char answer[ANSWER_BUF_SIZE];

    for (;;) {
        printf("Введите целые числа через пробел: ");
        fflush(stdout);

        int status = read_line(line, (int)sizeof(line));
        if (status == -1) {
            puts("\nВвод завершён.");
            break;
        }
        if (status == 0) {
            puts("Слишком длинная строка. Попробуйте снова.");
            continue;
        }

        if (!parse_queue_from_line(line, &queue)) {
            puts("Ошибка ввода: введите одно или несколько целых чисел через пробел.");
            continue;
        }

        if (!save_queue_to_file(DEFAULT_FILE, "w", "Исходный ряд:", &queue)) {
            fprintf(stderr, "Не удалось записать исходный ряд в '%s'.\n", DEFAULT_FILE);
            queue_clear(&queue);
        } else {
            selection_sort(&queue);

            if (!save_queue_to_file(DEFAULT_FILE, "a", "Отсортированный ряд:", &queue)) {
                fprintf(stderr, "Не удалось записать отсортированный ряд в '%s'.\n", DEFAULT_FILE);
            } else {
                printf("Результат сохранён в файл '%s':\n", DEFAULT_FILE);
                if (!print_file(DEFAULT_FILE)) {
                    fprintf(stderr, "Не удалось вывести файл '%s'.\n", DEFAULT_FILE);
                }
            }

            queue_clear(&queue);
        }

        int repeat = 0;
        for (;;) {
            printf("Повторить работу? (y/n): ");
            fflush(stdout);

            int ans_status = read_line(answer, (int)sizeof(answer));
            if (ans_status == -1) {
                repeat = 0;
                break;
            }
            if (ans_status == 0) {
                puts("Введите y или n.");
                continue;
            }
            if (strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0) {
                repeat = 1;
                break;
            }
            if (strcmp(answer, "n") == 0 || strcmp(answer, "N") == 0) {
                repeat = 0;
                break;
            }
            puts("Введите y или n.");
        }

        if (!repeat) {
            break;
        }
    }

    queue_clear(&queue);
    return 0;
}