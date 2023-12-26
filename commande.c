#include "commande.h"

int commande_interne(char *ligne, int *res, char *end, listeJobs *lJobs){
    char *ligneTmp = strdup(ligne);
    char *args = strtok(ligne, " ");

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
                    return -1;

                } else if(nbrArguments(ligneTmp, 2) == 0){
                    strncpy(end, args, sizeof(end) - 1);
                    end[sizeof(end) - 1] = '\0';
                    free(ligneTmp);
                    return -1;
                }

            }else if(strcmp(args, "jobs") == 0){
                if((args = strtok(NULL, " ")) != NULL){
                    char *args2 = strtok(NULL, " ");
                    if(args[0] == '-') *res = afficheJobs(lJobs, args, args2);
                    else *res = afficheJobs(lJobs, NULL, args);

                }else *res = afficheJobs(lJobs, NULL, NULL);

            }else if(strcmp(args, "kill") == 0){
                if((args = strtok(NULL, " ")) != NULL){
                    if(args[0] == '%') *res = killC(lJobs, -1, args);
                    else if(args[0] == '-') *res = killC(lJobs, atoi(args + 1), strtok(NULL, " "));
                    else *res = killC(lJobs, -1, args);

                }
        }else{
            free(ligneTmp);
            return 1;
        }
    }

    free(ligneTmp);
    return 0;
}

int redirection(char *ligne, listeJobs *lJobs) {
    return 1;
}

int commande_externe(char *lignetmp, listeJobs *lJobs, listeMaj *liste) {
    int arrierePlan = 0;
    char *ligne = strdup(lignetmp);

    // Vérifie si la commande doit s'exécuter en arrière-plan
    if (ligne[strlen(ligne) - 1] == '&') {
        arrierePlan = 1;
        // Supprime le '&' à la fin de la ligne
        ligne[strlen(ligne) - 2] = '\0';
    }

    pid_t pid = fork();

    Job *job = creationJob(lJobs -> nbrJobs + 1, pid, ligne);   
    ajoutJobs(lJobs, job);

    if (pid < 0) {
        perror("fork");
        free(ligne);
        return 1;

    } else if (pid == 0) {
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
            exit(-1);
        }
    } else {
        // Processus père

        if (!arrierePlan) {
            int enfant;
            pid_t tmp = waitpid(pid, &enfant, WUNTRACED | WCONTINUED);
            int res = WEXITSTATUS(enfant);

            if(tmp != -1 && res != -1){
                if (WIFEXITED(enfant)){
                    supressionDJob(lJobs);
                    //miseAJour(lJobs, liste);

                }else if(WIFSIGNALED(enfant)){
                    job -> etatJob = Killed;
                    lJobs -> surveilleJob--;
                    affichageJob(job, 0, 0);

                }else if(WIFSTOPPED(enfant)){
                    job -> etatJob = Stopped;
                    affichageJob(job, 0, 0);

                }else if (WIFCONTINUED(enfant)) {
                    lJobs -> liste[lJobs -> nbrJobs] -> etatJob = Running;
                    affichageJob(lJobs -> liste[lJobs -> nbrJobs], 0, 0);
                }
            }else {
                printf("Commande inconnue !\n");
                free(ligne);
                return 1;
            }
            free(ligne);
            return res;

        }else{
            affichageJob(job, 0, 0);
        }
    }
    free(ligne);
    //miseAJour(lJobs, liste);
    return 0;
}