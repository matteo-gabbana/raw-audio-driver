CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11

build/main: src/main.c
	$(CC) $(CFLAGS) src/main.c -o build/main -lm

clean:
	rm -f build/main