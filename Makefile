CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

all: doubly_linked_list

doubly_linked_list: doubly_linked_list.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f doubly_linked_list
