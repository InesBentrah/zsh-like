CC = gcc
CFLAGS = -Wall -g

all: jsh

jsh: commande.o aux.o main.o auxJobs.o fonctions.o
	$(CC) $(CFLAGS) -o jsh commande.o aux.o main.o auxJobs.o fonctions.o -lreadline -lhistory

commande.o:
	$(CC) $(CFLAGS) -c commande.c

aux.o:
	$(CC) $(CFLAGS) -c aux.c

main.o:
	$(CC) $(CFLAGS) -c main.c

auxJobs.o:
	$(CC) $(CFLAGS) -c auxJobs.c

fonctions.o:
	$(CC) $(CFLAGS) -c fonctions.c

run: jsh
	./jsh

clean:
	rm -rf *.o jsh