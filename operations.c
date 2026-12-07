#include <string.h>

#include "operations.h"

/* Пишет строку, заменяя все вхождения old на new_text. */
static void replace_all(const char *line, const char *old, const char *new_text, FILE *out)
{
    size_t old_len = strlen(old);
    const char *pos = line;
    const char *hit;

    while ((hit = strstr(pos, old)) != NULL) {
        fwrite(pos, 1, (size_t)(hit - pos), out);  /* текст до совпадения */
        fputs(new_text, out);                      /* замена              */
        pos = hit + old_len;                       /* идём за найденное   */
    }
    fputs(pos, out);                               /* хвост строки        */
}

void process_line(char op, const char *arg1, const char *arg2,
                  const char *line, int has_newline, FILE *out)
{
    if (op == 'd' && strstr(line, arg1) != NULL) {
        return;                        /* строку не пишем - она удалена */
    }
    if (op == 'p') {
        fputs(arg1, out);              /* текст в начало */
    }
    if (op == 'r') {
        replace_all(line, arg1, arg2, out);
    } else {
        fputs(line, out);
    }
    if (op == 's') {
        fputs(arg1, out);              /* текст в конец */
    }
    if (has_newline) {
        fputc('\n', out);
    }
}
