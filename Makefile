CC = gcc
CFLAGS = -Wall -g

all: jsh

jsh: commande.o aux.o main.o
	$(CC) $(CFLAGS) -o jsh commande.o aux.o main.o -lreadline -lhistory

commande.o:
	$(CC) $(CFLAGS) -c commande.c

aux.o:
	$(CC) $(CFLAGS) -c aux.c

main.o:
	$(CC) $(CFLAGS) -c main.c

run: jsh
	./jsh || true

distclean:
	rm -f *.o jsh