#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <stdio.h>

/* Обрабатывает одну строку и пишет результат в out.
 * op   - команда: 'r' (заменить), 'd' (удалить), 'p' (в начало), 's' (в конец)
 * line - строка БЕЗ '\n' (оканчивается на '\0')
 * has_newline - был ли '\n' в исходном файле */
void process_line(char op, const char *arg1, const char *arg2,
                  const char *line, int has_newline, FILE *out);

#endif
