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
char *etatToChar(enum etat etat);
void viderListe(listeJobs *lJobs);
void affichageJob(Job *job, int x, int fonction);
int getJob(listeJobs *lJobs, int pid);
Job* findJobById(listeJobs *lJobs, int jobId);
int miseAJour(listeJobs *lJobs, int x);
int miseAJourSupp(listeJobs *lJobs, int x);
void supprimerJob(listeJobs *lJob, Job *job);

#endif