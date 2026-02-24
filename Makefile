CC = gcc
CFLAGS = -Wall -Werror -Iinclude
LDFLAGS = -lSDL2

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

TARGET = chip8

.PHONY: all

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@ $(LDFLAGS)

clean:
	rm -rf src/*.o $(TARGET)
