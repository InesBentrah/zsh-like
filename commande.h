#ifndef COMMANDE_H
#define COMMANDE_H

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "aux.h"
#include "auxJobs.h"


int pwd();
int exitCommande(char* a);
int cd(char* ref);
int commande_externe(char *lignetmp, listeJobs *lJobs);
int afficheJobs(listeJobs *lJobs, char *option, char *jobs);
int killC(listeJobs *lJobs, int sig, char *id);
void sigchld_handler( int signo);
int redirection(char** tab, int taille, listeJobs *lJobs);

#endif