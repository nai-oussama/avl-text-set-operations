CC = cc
CFLAGS = -Wall -Wextra -std=c99
SRC = main.c menu.c operations.c TPlib.c

avl-sets: $(SRC) TPlib.h menu.h operations.h
	$(CC) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f avl-sets

.PHONY: clean
