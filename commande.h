#ifndef COMMANDE_H
#define COMMANDE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include "aux.h"
#include "auxJobs.h"
#include "fonctions.h"

int commande_externe(char *lignetmp, listeJobs *lJobs, listeMaj *listeMaj);
int redirection(char *ligne, listeJobs *lJobs);
int commande_interne(char *ligne, int *res, char *end, listeJobs *lJobs);

#endif