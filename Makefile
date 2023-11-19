CC = gcc
CFLAGS = -Wall -g

all: jsh

jsh: commande.o main.o
	$(CC) $(CFLAGS) -o jsh commande.o main.o -lreadline -lhistory

commande.o:
	$(CC) $(CFLAGS) -c commande.c

main.o:
	$(CC) $(CFLAGS) -c main.c

run: jsh
	./jsh || true

distclean:
	rm -f *.o jsh