#include "fonctions.h"

char StockAncienChemin[1024];

// renvoie le chemin absolue
int pwd(){
    char chemin[1025];
    //récupere le chemin et le stock dans chemin
    if(getcwd(chemin,1024) == NULL){
        printf("Erreur sur getcwd\n");
        return 1;
    }
    
    printf("%s\n",chemin);
    return 0;
}

// exit
int exitCommande(char* a){
    //transforme une chaine de caractère en entier
    int result = transformerStringEnInt(a);
    printf("Au revoir\n");
    exit(result);
}

int cd(char* ref){
    //pour stocker le chemin courant
    char cheminCourant[1025];

    //si ya rien après cd on rentre dans le if
    if(strcmp(ref,"")== 0){
        //on récupère le chemin absolue et on le stock dans StockAncienChemin
        if(getcwd(StockAncienChemin,1024) == NULL){
            printf("erreur lors du getcwd de cd rien\n");
            return 1;
        }else{
            //on se deplace avec chdir directement dans home à l'aide de getenv (=pour les variables d'environnement)
            if(chdir(getenv("HOME")) != 0){
                printf("erreur lors du chdir de cd rien\n");
                return 1;
            }
        }
    
    //si ref == -
    }else if(strcmp(ref,"-") == 0){
        //faut stocker le chemin actuel dans cheminCourant pour qu'après s'être déplacé dans StockAncienChemin on puisse placer  
	    //cheminCourant dans StockAncienChemin.

        if(getcwd(cheminCourant,1024) == NULL){
            printf("erreur lors du getcwd de cd -\n");
            return 1;
        }else{
            //on se deplace dans lancien chemin
            if(chdir(StockAncienChemin) != 0){
                printf("erreur lors du chdir de cd rien\n");
                return 1;
            }else{
                //on copie le chemin courant dans l'ancien car maintenant ça devient l'ancien
                strcpy(StockAncienChemin,cheminCourant);
            }
        }

    //ya une reference
    }else{
        //on stock le chemin dans StockAncienChemin
        if(getcwd(StockAncienChemin,1024) == NULL){
            printf("erreur lors du getcwd de cd ref\n");
            return 1;
        }else{
            //on fait un chdir de ref vu qu'on a deja la ref en argument
            if(chdir(ref) != 0){
                printf("erreur lors du chdir de cd ref\n");
                return 1;
            }
        }
    }

    return 0;
}

int afficheJobs(listeJobs *lJobs, char *option, char *jobs){
    if(lJobs == NULL){
        printf("Impossible d'accèder aux jobs crée par jsh !\n");
        return 1;
    }

    if(jobs != NULL){
        // On récupère l'identifiant du job passé en argument
        int id = atoi(jobs + 1);

        // On vérifie que cet identifiant est valide
        if((lJobs -> nbrJobs) < id || (lJobs -> nbrJobs) < 0 || id < 1){
            printf("L'identifiant de job donné est incorrect!\n");
            return 1;
        }

        // On affiche le job passé en argument
        if(lJobs -> liste[id] -> etatJob != Killed) affichageJob(lJobs -> liste[id], 0, 1);

    // si option ='-t', alors continue si option = NULL continue sur les autres conditions
    }else if(option == NULL){
        for(int i = 1; i < lJobs -> nbrJobs + 1; ++i){
            if(lJobs -> liste[i] -> etatJob != Killed && lJobs -> liste[i] -> etatJob != Done) affichageJob(lJobs -> liste[i], 0, 1);
        }
        
    }else if(strcmp(option, "-t") == 0){
        // On lance une boucle qui nous affichera tout les jobs
        for(int i = 1; i < lJobs -> nbrJobs + 1; ++i){
            if(lJobs -> liste[i] -> etatJob != Killed){
                affichageJob(lJobs -> liste[i], 1, 1);
                afficheProc(lJobs -> liste[i]);
            }
        }

    }else{
        // si aucun des deux alors ERREUR OPTION INVALIDE
        printf("L'option passé en argument est incorrect !\n");
        return 1;
    }
    
    return 0;
}

int killC(listeJobs *lJobs, int sig, char *id) {
    // si id = NULL -> erreur
    if (id == NULL) {
        printf("Numéro de jobs / processus incorrect !\n");
        return 1;
    }

    if (sig > 31 || sig < -1) {
        printf("Le signal envoyé n'existe pas !\n");
        return 1;
    }

    int sigBis = (sig == -1) ? SIGTERM : sig;

    // sinon if id[0] == % alors c'est un job sinon c'est un processus
    if (id[0] == '%') {
        int NbrId = atoi(id + 1);
        
        // Le numéro de job donné est incorrect
        if (NbrId < 1 || NbrId > lJobs->nbrJobs || lJobs->liste[NbrId] == NULL) {
            printf("L'identifiant de job donné est incorrect!\n");
            return 1;
        }
    
        // On recupere le job en question
        Job *job = lJobs -> liste[NbrId];

        // On envoie le signal à tous les processus du job
        if (kill(-(job -> gidProc), sigBis) == -1) {
            printf("L'appel à kill a échoué !\n");
            return 1;
        }

    } else {
        // On est dans le cas où l'identifiant passé en argument est le pid d'un processus
        pid_t idProcessus = atoi(id);

        // On envoie le signal au processus
        if (kill(idProcessus, sigBis) == -1) {
            printf("L'appel à kill a échoué !\n");
            return 1;
        }
    }

    return 0;
}

int bg(listeJobs *lJobs, int jobId) {
    if(lJobs == NULL){
        printf("La liste de jobs est vide ! \n");
        return 1;
    }

    Job *job = lJobs -> liste[jobId];

    if (job == NULL) {
        printf("Le job demandé n'existe pas !\n");
        return 1;
    }

    if(job -> gidProc == -1){
        printf("Job [%d] n'est pas en arrière-plan.\n", jobId);
        return 1;
    }

    if (kill(-(job -> gidProc), SIGCONT) < 0) {
        perror("kill (SIGCONT)");
        return 1;
    }

    job -> etatJob = Running;
    return 0;
}

int fg(listeJobs *lJobs, int jobId) {
    if(lJobs == NULL){
        printf("La liste de job est vide !\n");
        return 1;
    }

    Job *job = lJobs -> liste[jobId];

    if (job == NULL) {
        printf("Le job demandé n'existe pas !\n");
        return 1;
    }
    if (kill(-(job -> gidProc), SIGCONT) < 0) {
        perror("kill (SIGCONT)");
        return 1;
    }
    job -> etatJob = Running;

    // Attendre que le travail soit terminé
    int status;
    waitpid(job -> gidProc, &status, WUNTRACED);
    // Vous pouvez traiter davantage l'état du travail en fonction de la valeur de status
    if (WIFEXITED(status)) {
        // Le travail s'est terminé normalement
        job -> etatJob = Done;
        lJobs -> surveilleJob--;

    } else if (WIFSIGNALED(status)) {
        // Le travail a été tué par un signal
        job -> etatJob = Killed;
        affichageJob(job, 0, 0);
        lJobs -> surveilleJob--;
        
    } else if (WIFSTOPPED(status)) {
        // Le travail a été arrêté par un signal
        job -> etatJob = Stopped;
        affichageJob(job, 0, 0);
    }
    return 0;
}
