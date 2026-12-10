CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
TARGET = apc
OBJECTS = main.o bigint.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

main.o: main.c bigint.h
	$(CC) $(CFLAGS) -c main.c

bigint.o: bigint.c bigint.h
	$(CC) $(CFLAGS) -c bigint.c

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
