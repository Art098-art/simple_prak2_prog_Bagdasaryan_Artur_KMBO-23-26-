CC = gcc
CFLAGS = -std=gnu11 -Wall -Wextra -g
TARGET = sed_simplified
SOURCES = main.c operations.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = operations.h

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c -o $@ $<

test: all
# -r: замена всех вхождений
	printf 'hello old old\nno match here\n' > test.in
	printf 'hello new new\nno match here\n' > test.exp
	./$(TARGET) test.in -r old new
	diff test.exp test.in
# -r: пустая замена (текст просто удаляется)
	printf 'foo bar\n' > test.in
	printf ' bar\n' > test.exp
	./$(TARGET) test.in -r foo ""
	diff test.exp test.in
# -r: нет совпадений, файл не меняется
	printf 'abc\n' > test.in
	printf 'abc\n' > test.exp
	./$(TARGET) test.in -r zzz y
	diff test.exp test.in
# -d: удаление строк
	printf 'a\nDEBUG x\nb\n' > test.in
	printf 'a\nb\n' > test.exp
	./$(TARGET) test.in -d DEBUG
	diff test.exp test.in
# -p: добавление в начало (в том числе к пустой строке)
	printf 'a\n\nb\n' > test.in
	printf '> a\n> \n> b\n' > test.exp
	./$(TARGET) test.in -p "> "
	diff test.exp test.in
# -s: добавление в конец
	printf 'a\nb' > test.in
	printf 'a!\nb!' > test.exp
	./$(TARGET) test.in -s "!"
	diff test.exp test.in
	@echo "Все тесты пройдены"

clean:
	rm -f $(OBJECTS) $(TARGET)
