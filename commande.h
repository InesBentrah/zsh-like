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

int commande_externe(char *lignetmp, listeJobs *lJobs);
int redirection(char** tab, int taille,int* res, char* end, listeJobs *lJobs);
int commande_interne(char *ligne, int *res, char *end, listeJobs *lJobs);

int fg(listeJobs *lJobs, int jobId);
int bg(listeJobs *lJobs, int jobId);
#endif