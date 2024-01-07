#ifndef COMMANDE_H
#define COMMANDE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "aux.h"
#include "auxJobs.h"
#include "fonctions.h"

int commande_externe(char *lignetmp, listeJobs *lJobs, struct sigaction act);
int redirection(char** tab, int taille,int* res, char* end, listeJobs *lJobs, struct sigaction act);
int commande_interne(char *ligne, int *res, char *end, listeJobs *lJobs, struct sigaction act);

#endif