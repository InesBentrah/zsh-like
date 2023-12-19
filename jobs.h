#ifndef JOBS_H
#define JOBS_H

typedef enum etat{
    Running, Stopped, Detached, Killed, Done
}etat;

typedef struct Job Job;
struct Job{
    int id;
    pid_t gidProc;
    pid_t tabProc[512];
    int cptProc;
    etat etatJob;
    char cmds[1025];
};

typedef struct listeJobs listeJobs;
struct listeJobs{
    int nbrJobs;
    Job *liste[512];
    int surveilleJob;
};

#endif