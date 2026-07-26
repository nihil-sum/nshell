CC=gcc

CFLAGS=-Wall -Wextra -g -Iinclude


SRC=$(wildcard src/*.c)

OBJ=$(SRC:.c=.o)


TARGET=shell



all: $(TARGET)



$(TARGET): $(OBJ)

	$(CC) $(OBJ) -Iinclude -o $(TARGET)



clean:

	rm -f $(OBJ) $(TARGET)



