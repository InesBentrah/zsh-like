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
int killC(listeJobs *lJobs, int sig, char *id);
int fg(listeJobs *lJobs, int jobId);
int bg(listeJobs *lJobs, int jobId);

#endif