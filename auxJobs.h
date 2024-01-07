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
void ajoutJobs(listeJobs *lJobs, Job *job);
int ajoutProcJob(Job *job, pid_t pid, char *cmd);
char *etatToChar(enum etat etat);
void libererJob(Job *job);
void viderListe(listeJobs *lJobs);
void affichageJob(Job *job, int x, int fonction);
int miseAJour(listeJobs *lJobs, int x);
int miseAJourSupp(listeJobs *lJobs);
void supprimerJob(listeJobs *lJob, Job *job);
void afficheProc(Job *job);

#endif