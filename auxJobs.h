#ifndef AUXJOBS_H
#define AUXJOBS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>

#include "jobs.h"

Job *creationJob(int nb, int pid, char *cmd);
listeJobs *creationListe();
void supressionDJob(listeJobs *lJobs);
void ajoutJobs(listeJobs *lJobs, Job *job);
char *etatToChar(enum etat etat);
void viderListe(listeJobs *lJobs);
void affichageJob(Job *job, int x, int fonction);
int getJob(listeJobs *lJobs, int pid);
listeMaj *creationMJ();
int miseAJour(listeJobs *lJobs, listeMaj *listeMaj);
void update(listeMaj *listeMaj, listeJobs *lJobs);

#endif