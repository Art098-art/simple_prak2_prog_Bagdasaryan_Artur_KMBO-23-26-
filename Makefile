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
	sh tests/run_tests.sh ./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)
