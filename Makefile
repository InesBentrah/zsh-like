CC=gcc #Le compilateur à utiliser
TARGET=jsh #Nom du fichier à créer

all:
	$(CC) -o $(TARGET) -I -Wall -g commande.c jsh.c -lreadline
distclean:
	rm $(TARGET)