#ifndef AUX_H
#define AUX_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// On définit ici la valeur maximale de charactères du prompt
# define MAX_CHAR 30

void adressePrompt(char *chemin, int jobs);
int nbrArguments(char *test);
int transformerStringEnInt(char* a);
int forcerExit();
char **extract_red(char *ligne);

#endif