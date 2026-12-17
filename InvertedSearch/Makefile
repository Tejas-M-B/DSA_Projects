CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = inverted_search
OBJECTS = main.o index.o search.o database.o

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

main.o: main.c inverted_search.h
	$(CC) $(CFLAGS) -c main.c

index.o: index.c inverted_search.h
	$(CC) $(CFLAGS) -c index.c

search.o: search.c inverted_search.h
	$(CC) $(CFLAGS) -c search.c

database.o: database.c inverted_search.h
	$(CC) $(CFLAGS) -c database.c

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: clean
