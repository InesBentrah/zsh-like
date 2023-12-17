CC = gcc
CFLAGS = -Wall -g

all: jsh

jsh: commande.o aux.o main.o auxJobs.o
	$(CC) $(CFLAGS) -o jsh commande.o aux.o main.o auxJobs.o -lreadline -lhistory

commande.o:
	$(CC) $(CFLAGS) -c commande.c

aux.o:
	$(CC) $(CFLAGS) -c aux.c

main.o:
	$(CC) $(CFLAGS) -c main.c

auxJobs.o:
	$(CC) $(CFLAGS) -c auxJobs.c

run: jsh
	./jsh

clean:
	rm -f *.o jsh