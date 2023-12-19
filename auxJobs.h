#ifndef AUXJOBS_H
#define AUXJOBS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "jobs.h"

Job *creationJob(int nb, int pid, char *cmd);
listeJobs *creationListe();
listeJobs *ajoutJobs(listeJobs *lJobs, Job *job);
int getNbrJobs(listeJobs *lJobs);
void updateEtatJobs(listeJobs *lJobs, Job *job, int sig);
char *etatToChar(enum etat etat);
void viderListe(listeJobs *lJobs);
void affichageJob(Job *job, int x);
int getJob(listeJobs *lJobs, int pid);

#endif