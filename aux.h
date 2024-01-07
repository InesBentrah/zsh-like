#ifndef AUX_H
#define AUX_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "auxJobs.h"

// On définit ici la valeur maximale de charactères du prompt
# define MAX_CHAR 30

void adressePrompt(char *chemin, int jobs);
int nbrArguments(char *test, int val);
int transformerStringEnInt(char* a);
char **extract_red(char *ligne);
void freeTab(char** tab);
void ignSignaux();
void dftSignaux(struct sigaction act);

#endif