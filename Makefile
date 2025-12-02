CC = gcc
CFLAGS = -Wall -Wextra -std=c17

flashcard: src/main.c
	$(CC) $(CFLAGS) src/main.c -o flashcard

clean:
	rm -f flashcard
