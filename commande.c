#include "commande.h"
#include <bits/waitflags.h>

int commande_interne(char *ligne, int *res, char *end, listeJobs *lJobs){
    char *ligneTmp = strdup(ligne);
    char *cmd = strdup(ligne);
    char *args = strtok(cmd, " ");

    if(args != NULL) {
        if(strcmp(args, "cd") == 0){
            // il n'y a pas d'arguments donc retour à la racine
            if((args = strtok(NULL, " ")) == NULL) *res = cd("");
            else if(nbrArguments(ligneTmp, 2) == 0) *res = cd(args);

        }else if(strcmp(args, "pwd") == 0){
            if(nbrArguments(ligneTmp, 1) == 0) *res = pwd();

        }else if(strcmp(args, "?") == 0){
            if(nbrArguments(ligneTmp, 1) == 0) printf("%d\n", *res);
            *res = 0; 

        }else if(strcmp(args, "exit") == 0){
        // On doit verifier si jobs == 0 sinon impossible
            if((lJobs -> surveilleJob) != 0){
                fprintf(stderr, "Vous ne pouvez pas quittez jsh ! Des jobs sont en cours !\n");
                *res = 1;

            } else if((args = strtok(NULL, " ")) == NULL || args[0] == '\0'){  
                // On convertit la valeur de res en chaine de caractères
                snprintf(end, 100, "%d", *res);
                free(ligneTmp);
                free(cmd);
                return -1;

            } else if(nbrArguments(ligneTmp, 2) == 0){
                strncpy(end, args, sizeof(end) - 1);
                end[sizeof(end) - 1] = '\0';
                free(ligneTmp);
                free(cmd);
                return -1;
            }

        }else if(strcmp(args, "jobs") == 0){
            if((args = strtok(NULL, " ")) != NULL){
                char *args2 = strtok(NULL, " ");
                if(args[0] == '-') *res = afficheJobs(lJobs, args, args2);
                else *res = afficheJobs(lJobs, NULL, args);

            }else{
                miseAJourSupp(lJobs, 1);
                if(lJobs -> surveilleJob > 0) afficheJobsDone(lJobs);
                *res = afficheJobs(lJobs, NULL, NULL);
            }

        }else if(strcmp(args, "kill") == 0){
            if((args = strtok(NULL, " ")) != NULL){
                if(args[0] == '%') *res = killC(lJobs, -1, args);
                else if(args[0] == '-') *res = killC(lJobs, atoi(args + 1), strtok(NULL, " "));
                else *res = killC(lJobs, -1, args);

            }
        }else if (strcmp(args, "bg") == 0) {
            if((args = strtok(NULL, " ")) != NULL && args[0] == '%') {
                bg(lJobs,  atoi(args + 1));
            } else {
                printf("Usage: bg %%jobid\n");
            }
        }
        else if (strcmp(args, "fg") == 0) {
            if((args = strtok(NULL, " ")) != NULL && args[0] == '%') {
                fg(lJobs,  atoi(args + 1));
            } else {
                printf("Usage: fg %%jobid\n");
            }
        }else{
            free(cmd);
            free(ligneTmp);
            return 1;
        }
    }

    free(cmd);
    free(ligneTmp);
    return 0;
}

int redirection(char** tab, int taille, int *res, char *end, listeJobs *lJobs) {
    int canalAff[3]={-1,-1,-1};
    int fd_temp;
    int err = 0;

    for (int i = 1; i < taille; i += 2) {
        // Rediriger l'entrée standard si la redirection actuelle est une entrée
        if (strcmp(tab[i], "<") == 0) {
            fd_temp = open(tab[i + 1], O_RDONLY);
            if (fd_temp < 0) {
                perror("open");
                err = 1;
                // Restaurer les descripteurs de fichiers
                for(int i = 0; i < 3; i++) {
                    if(canalAff[i] != -1) {
                        dup2(canalAff[i], i); // Restaurer le descripteur de fichier
                        close(canalAff[i]);   // Fermer le descripteur de fichier temporaire
                    }
                }
                return 1;
            }
            canalAff[0] = dup(STDIN_FILENO);
            dup2(fd_temp, STDIN_FILENO);
            close(fd_temp);
        }

        // Rediriger la sortie standard si la redirection actuelle est une sortie
        if (strcmp(tab[i], ">") == 0 || strcmp(tab[i], ">>") == 0 || strcmp(tab[i], ">|") == 0) {

            fd_temp = open(tab[i + 1], O_WRONLY | O_CREAT | 
            (strcmp(tab[i], ">>") == 0 ? O_APPEND : ((strcmp(tab[i], ">") == 0) ? O_EXCL : O_TRUNC)), 0664);
            if (fd_temp < 0) {
                perror("open");
                err = 1;
                // Restaurer les descripteurs de fichiers
                for(int i = 0; i < 3; i++) {
                    if(canalAff[i] != -1) {
                        dup2(canalAff[i], i); // Restaurer le descripteur de fichier
                        close(canalAff[i]);   // Fermer le descripteur de fichier temporaire
                    }
                }
                return 1;
            }
            canalAff[1] = dup(STDOUT_FILENO);
            dup2(fd_temp, STDOUT_FILENO);
            close(fd_temp);
        }

        // Rediriger la sortie d'erreur standard si la redirection actuelle est une sortie d'erreur
        if (strcmp(tab[i], "2>") == 0 || strcmp(tab[i], "2>>") == 0 || strcmp(tab[i], "2>|") == 0) {
            fd_temp = open(tab[i + 1], O_WRONLY | O_CREAT | 
            (strcmp(tab[i], "2>>") == 0 ? O_APPEND :  ((strcmp(tab[i], "2>") == 0) ? O_EXCL : O_TRUNC)), 0664);
            if (fd_temp < 0) {
                perror("open");
                err = 1;
                // Restaurer les descripteurs de fichiers
                for(int i = 0; i < 3; i++) {
                    if(canalAff[i] != -1) {
                        dup2(canalAff[i], i); // Restaurer le descripteur de fichier
                        close(canalAff[i]);   // Fermer le descripteur de fichier temporaire
                    }
                }
                return 1;
            }
            canalAff[2] = dup(STDERR_FILENO);
            dup2(fd_temp, STDERR_FILENO);
            close(fd_temp);
        }
    }

    int tmp=0;
    int status;

    switch(fork()){
        case -1:
            printf("Erreur lors de la création du fils !\n");
            exit(1);

        case 0:
            if((tmp=commande_interne(tab[0], res, end, lJobs)) == 1){
                *res =  commande_externe(tab[0], lJobs); 
            }   
            exit(err);

        default: // Processus parent
            // Attendre que le processus fils se termine et récupérer son statut
            wait(&status);

            for(int i=0;i<3;i++){
                if(canalAff[i] != -1) dup2(canalAff[i], i);
                close(canalAff[i]);
            }  

            // Vérifier si le processus fils s'est terminé normalement
            if (WIFEXITED(status)) {
                // Récupérer la valeur de retour du processus fils
                int exit_status = WEXITSTATUS(status);
                // Restaurer les descripteurs de fichiers
                for(int i = 0; i < 3; i++) {
                    if(canalAff[i] != -1) {
                        dup2(canalAff[i], i); // Restaurer le descripteur de fichier
                        close(canalAff[i]);   // Fermer le descripteur de fichier temporaire
                    }
                }
                return exit_status;
            } else {
                // Le processus fils ne s'est pas terminé normalement
                // Restaurer les descripteurs de fichiers
                for(int i = 0; i < 3; i++) {
                    if(canalAff[i] != -1) {
                        dup2(canalAff[i], i); // Restaurer le descripteur de fichier
                        close(canalAff[i]);   // Fermer le descripteur de fichier temporaire
                    }
                }
                return 1;
            }
    }
    // Restaurer les descripteurs de fichiers
    for(int i = 0; i < 3; i++) {
        if(canalAff[i] != -1) {
            dup2(canalAff[i], i); // Restaurer le descripteur de fichier
            close(canalAff[i]);   // Fermer le descripteur de fichier temporaire
        }
    }
    return 1;
}


int commande_externe(char *lignetmp, listeJobs *lJobs) {
    int arrierePlan = 0;
    char *ligne = strdup(lignetmp);

    // Vérifie si la commande doit s'exécuter en arrière-plan
    if (ligne[strlen(ligne) - 1] == '&') {
        arrierePlan = 1;
        // Supprime le '&' à la fin de la ligne
        ligne[strlen(ligne) - 2] = '\0';
    }
    Job *job;
    pid_t pid = fork();

    if(arrierePlan){
        job = creationJob(lJobs -> nbrJobs + 1, pid, ligne);   
        ajoutJobs(lJobs, job);
    }

    if (pid < 0) {
        perror("fork");
        free(ligne);
        return 1;

    } else if (pid == 0) {
        signal(SIGINT, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        signal(SIGTSTP, SIG_DFL);
        signal(SIGTTIN, SIG_DFL);
        signal(SIGTTOU, SIG_DFL);
        signal(SIGCHLD, SIG_DFL);
        
        setpgid(0, 0);

        // Divise la ligne en arguments
        char *token;
        char *args[512];  // Ajustez la taille selon vos besoins
        int i = 0;

        token = strtok(ligne, " ");
        while (token != NULL) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }

        args[i] = NULL;  // Marqueur de fin d'arguments
        // Exécute la commande
        if(execvp(args[0], args) < 0){
            // En cas d'échec de l'exécution
            perror("execvp");
            free(ligne);
            exit(1);
        }
    } else {
        // Processus père
        if (!arrierePlan) {
            // On ignore les signaux SIGINT
            ignSignaux();

            if (isatty(STDIN_FILENO)){ 
               // On met le groupe de processus du fils en avant-plan
                if(tcsetpgrp(STDIN_FILENO, pid) == -1) {
                    // printf("erreur tcsetpgrp\n");
                    perror("tcsetpgrp child");
             }
            }
            
            int enfant;
            pid_t tmp = waitpid(pid, &enfant, WUNTRACED);
            if (isatty(STDIN_FILENO)){ 
                // Après que le fils a terminé, remettre le groupe de processus du père en avant-plan
                if(tcsetpgrp(STDIN_FILENO, getpgrp()) == -1) {

                    perror("tcsetpgrp parent");
                    // Handle error
                }
            }

            int res = WEXITSTATUS(enfant);

            if(tmp != -1){
               if(WIFSTOPPED(enfant)){
                    job = creationJob(lJobs -> nbrJobs + 1, pid, ligne);   
                    job -> etatJob = Stopped;
                    ajoutJobs(lJobs, job);
                    miseAJour(lJobs, 0);
                    affichageJob(job, 0, 0);
                }
            }else {
                printf("Commande inconnue !\n");
                free(ligne);
                return 1;
            }

            free(ligne);
            miseAJour(lJobs, 0);
            return res;

        }else{
            affichageJob(job, 0, 0);
        }
    }

    free(ligne);
    return 0;
}


int bg(listeJobs *lJobs, int jobId) {
    if(lJobs == NULL){
        printf("Aucun job en cours.\n");
        return 1;
    }
    Job *job = findJobById(lJobs, jobId);
    if (job == NULL) {
        printf("Job [%d] non trouvé.\n", jobId);
        return 1;
    }
    if(job->gidProc == -1){
        printf("Job [%d] n'est pas en arrière-plan.\n", jobId);
        return 1;
    }
    if (kill(-(job->gidProc), SIGCONT) < 0) {
        perror("kill (SIGCONT)");
        return 1;
    }
    job->etatJob = Running;
    return 0;
}

int fg(listeJobs *lJobs, int jobId) {
    if(lJobs == NULL){
        printf("Aucun job en cours.\n");
        return 1;
    }
    Job *job = findJobById(lJobs, jobId);
    if (job == NULL) {
        printf("Job [%d] non trouvé.\n", jobId);
        return 1;
    }
    if (kill(-(job->gidProc), SIGCONT) < 0) {
        perror("kill (SIGCONT)");
        return 1;
    }
    job->etatJob = Running;
    // Attendre que le travail soit terminé
    int status;
    waitpid(job->gidProc, &status, WUNTRACED);
    // Vous pouvez traiter davantage l'état du travail en fonction de la valeur de status
    if (WIFEXITED(status)) {
        // Le travail s'est terminé normalement
        job->etatJob = Done;
    } else if (WIFSIGNALED(status)) {
        // Le travail a été tué par un signal
        job->etatJob = Killed;
    } else if (WIFSTOPPED(status)) {
        // Le travail a été arrêté par un signal
        job->etatJob = Stopped;
    }
    return 0;
}