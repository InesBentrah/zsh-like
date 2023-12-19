#ifndef JOBS_H
#define JOBS_H

enum etat{ 
    Running, Stopped, Detached, Killed, Done
};

typedef struct Job Job;
struct Job{
    int id;
    int gidProc;//pid du processus
    enum etat etatJob;
    char cmds[1025];
};

typedef struct listeJobs listeJobs;
struct listeJobs{
    int nbrJobs;
    Job *liste[512];
};

#endif