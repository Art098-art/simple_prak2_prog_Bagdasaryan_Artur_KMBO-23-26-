#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "operations.h"

static void print_usage(void)
{
    fputs("Использование:\n"
          "  sed_simplified FILE -r \"old\" \"new\"   заменить все вхождения old на new\n"
          "  sed_simplified FILE -d \"text\"        удалить строки, содержащие text\n"
          "  sed_simplified FILE -p \"text\"        добавить text в начало каждой строки\n"
          "  sed_simplified FILE -s \"text\"        добавить text в конец каждой строки\n",
          stderr);
}

/* Читает файл построчно, результат пишет во временный файл и только при
   успехе подменяет им исходный (при ошибке оригинал остаётся целым.) */
static int process_file(const char *path, char op, const char *arg1, const char *arg2)
{
    char tmp_path[4096];
    snprintf(tmp_path, sizeof tmp_path, "%s.tmp", path);

    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return 1;
    }
    FILE *out = fopen(tmp_path, "w");
    if (out == NULL) {
        perror(tmp_path);
        fclose(in);
        return 1;
    }

    char *line = NULL;
    size_t cap = 0;
    ssize_t n;
    while ((n = getline(&line, &cap, in)) != -1) {
        int has_newline = (n > 0 && line[n - 1] == '\n');
        if (has_newline) {
            line[n - 1] = '\0';        /* снимаем перевод строки */
        }
        process_line(op, arg1, arg2, line, has_newline, out);
    }
    free(line);

    int failed = ferror(in) || ferror(out);  /* ошибка чтения или записи */
    fclose(in);
    if (fclose(out) != 0) {                  /* fclose сбрасывает буфер на диск */
        failed = 1;
    }
    if (failed || rename(tmp_path, path) != 0) {
        fprintf(stderr, "ошибка чтения или записи файла '%s'\n", path);
        remove(tmp_path);
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    /* Команда - второй аргумент вида -r, -d, -p или -s. */
    char op = 0;                       /* 0 означает «команды нет» */
    if (argc >= 3 && strlen(argv[2]) == 2 && argv[2][0] == '-') {
        op = argv[2][1];               /* буква после дефиса */
    }

    /* -r принимает два аргумента, остальные команды один. */
    int need_argc;
    if (op == 'r') {
        need_argc = 5;                 /* программа, файл, -r, что, на что */
    } else {
        need_argc = 4;                 /* программа, файл, команда, текст */
    }

    if (op == 0 || strchr("rdps", op) == NULL || argc != need_argc) {
        fprintf(stderr, "Ошибка: неверные аргументы или неизвестная команда\n");
        print_usage();
        return 1;
    }
    if ((op == 'r' || op == 'd') && argv[3][0] == '\0') {
        fprintf(stderr, "Ошибка: пустой шаблон поиска\n");
        return 1;
    }

    const char *arg2;
    if (op == 'r') {
        arg2 = argv[4];                /* текст замены есть только у -r */
    } else {
        arg2 = NULL;                   /* у остальных команд его нет */
    }

    return process_file(argv[1], op, argv[3], arg2);
}
