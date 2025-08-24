CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -O2 `sdl2-config --cflags` -Iinclude
LDFLAGS=`sdl2-config --libs`

SRC=$(wildcard src/*.c)
OBJ=$(SRC:.c=.o)
BIN=jeu_sdl

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f src/*.o $(BIN)

.PHONY: all clean
