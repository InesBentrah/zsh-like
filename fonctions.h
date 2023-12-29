#ifndef FONCTIONS_H
#define FONCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aux.h"
#include "auxJobs.h"

int pwd();
int exitCommande(char* a);
int cd(char* ref);
int afficheJobs(listeJobs *lJobs, char *option, char *jobs);
void afficheJobsDone(listeJobs *lJobs);
int killC(listeJobs *lJobs, int sig, char *id);

#endif