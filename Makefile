CC = gcc
CFLAGS = -Wall -Wextra -std=c11

build/main: src/main.c
	$(CC) $(CFLAGS) src/main.c -o build/main

clean:
	rm -f build/main