CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -Iinclude

build/main: src/main.c
	$(CC) $(CFLAGS) src/*.c -o build/main -lm

clean:
	rm -f build/main