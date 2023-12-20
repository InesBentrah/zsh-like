#include "commande.h"

char StockAncienChemin[1024];
extern listeJobs *lJobs;//extern pour pouvoir l'utiliser dans commande_externe
// renvoie le chemin absolue
int pwd(){
    char chemin[1025];
    //récupere le chemin et le stock dans chemin
    if(getcwd(chemin,1024)== NULL){
        fprintf(stderr, "Erreur sur getcwd\n");
        return 1;
    }
    
    printf("%s\n",chemin);
    //free(chemin);
    return 0;
}

// exit
int exitCommande(char* a){
    //transforme une chaine de caractère en entier
    int result = transformerStringEnInt(a);

    if(result == 0){
        printf("Au revoir\n");
        exit(0);
    }else{
        //renvoie avec le result
        printf("Au revoir\n");
        exit(result);
    }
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
    //on free cheminCourant vu qu'on l'a malloc
    return 0;
}

int commande_externe(char *lignetmp, listeJobs *lJobs) {
    int arrierePlan = 0;
    char *ligne = strdup(lignetmp);

    // Vérifie si la commande doit s'exécuter en arrière-plan
    if (ligne[strlen(ligne) - 1] == '&') {
        arrierePlan = 1;
        ligne[strlen(ligne) - 1] = '\0';  // Supprime le '&' à la fin de la ligne
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        free(ligne);
        return -1;
    } else if (pid == 0) {
        if (arrierePlan) {
            setpgid(0, 0);  // Définit un nouveau groupe de processus
        }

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

        // Exécute la commande avec les redirections
        execvp(args[0], args);

        // En cas d'échec de l'exécution
        perror("execvp");
        free(ligne);
        exit(EXIT_FAILURE);
    } else {
        // Processus père

        //afficheJobs(lJobs, NULL, NULL);
        if (!arrierePlan) {
            int status;
            waitpid(pid, &status, WUNTRACED);
            free(ligne);
            if (WIFEXITED(status)) return WEXITSTATUS(status);
            else {
                printf("Erreur lors de la fermeture du processus enfant.\n");
                return 1;
            }
        } else {
            Job *job = creationJob(lJobs->nbrJobs + 1, pid, ligne);
            affichageJob(job, 0);
            ajoutJobs(lJobs, job);
            //updateEtatJobs(lJobs, job, 0);
        }
    }

    free(ligne);
    return 0;
}

//vois si creer deux fonction distinctes pour jobs actifs, processus et jobs perso
int afficheJobs(listeJobs *lJobs, char *option, char *jobs){
    if(lJobs == NULL){
        printf("Impossible d'accèder aux jobs crée par jsh !\n");
        return 1;
    }

    miseAJour(lJobs);

    if(jobs != NULL){
        // On récupère l'identifiant du job passé en argument
        int id = atoi(jobs + 1);

        // On vérifie que cet identifiant est valide
        if((lJobs -> nbrJobs) < id || (lJobs -> nbrJobs) < 0 || id < 1){
            printf("L'identifiant de job donné est incorrect!\n");
            return 1;
        }

        affichageJob(lJobs -> liste[id], 0);
        if(lJobs -> liste[id] -> etatJob == Done) lJobs -> surveilleJob--;

    // si option ='-t', alors continue si option = NULL continue sur les autres conditions
    }else if(option == NULL){
        for(int i = 1; i < lJobs -> nbrJobs + 1; ++i){
            affichageJob(lJobs -> liste[i], 0);
            if(lJobs -> liste[i] -> etatJob == Done) lJobs -> surveilleJob--;
        }
        
    }else if(strcmp(option, "-t") == 0){
        // On lance une boucle qui nous affichera tout les jobs
        for(int i = 1; i < lJobs -> nbrJobs + 1; ++i){
            affichageJob(lJobs -> liste[i], 1);
            if(lJobs -> liste[i] -> etatJob == Done) lJobs -> surveilleJob--;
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

        Job *job = lJobs->liste[NbrId];

        // On envoie le signal à tous les processus du job
        for (int i = 0; i < 512; i++) {
            if (job -> tabProc[i] != 0) {
                if (kill(job -> tabProc[i], sigBis) == -1) {
                    perror("L'appel à kill a échoué !");
                    return 1;
                }
            } else {
                break;
            }
        }

        // On met à jour l'état du job
        updateEtatJobs(lJobs, job, sigBis);
    } else {
        // On est dans le cas où l'identifiant passé en argument est le pid d'un processus
        pid_t idProcessus = atoi(id);

        // On envoie le signal au processus
        if (kill(idProcessus, sigBis) == -1) {
            perror("L'appel à kill a échoué !");
            return 1;
        }

        // On met à jour l'état du job (si le processus correspond à un job)
        int tmp = getJob(lJobs, idProcessus);
        if (tmp != -1) {
            updateEtatJobs(lJobs, lJobs -> liste[tmp], sigBis);
        }
    }

    return 0;
}

void sigchld_handler( int signo) {
    int status;
    pid_t child_pid;

    while ((child_pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status) || WIFSIGNALED(status)) {
            // Recherche et mise à jour de l'état du travail correspondant en fonction de child_pid
            int job_id = getJob(lJobs, child_pid);
            if (job_id != -1) {
                updateEtatJobs(lJobs, lJobs->liste[job_id], 0); // 0 = "done"
            }
        }
    }
}

int redirection(char** tab, int taille, listeJobs *lJobs) {
    int fd = STDOUT_FILENO;  // Initialisé à la sortie standard
    int fd_temp;

    for (int i = 1; i < taille; i += 2) {
        if(tab[i] != NULL){
            if(strcmp(tab[i],"<")==0){
                fd_temp = open(tab[i+1], O_RDONLY);
                dup2(fd_temp, 0);
            } else if(strcmp(tab[i],">")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_EXCL, 0644);
                dup2(fd_temp, 1);
            } else if(strcmp(tab[i],">|")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
                dup2(fd_temp, 1);
            } else if(strcmp(tab[i],">>")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_APPEND, 0644);
                dup2(fd_temp, 1);
            } else if(strcmp(tab[i],"2>")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_EXCL, 0644);
                dup2(fd_temp, 2);
            } else if(strcmp(tab[i],"2>|")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
                dup2(fd_temp, 2);
            } else if(strcmp(tab[i],"2>>")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_APPEND, 0644);
                dup2(fd_temp, 2);
            } else {
                printf("erreur de redirection: %s\n", tab[i]);
                return 1;
            }

            if (fd_temp < 0) {
                perror("open");
                return 1;
            }

            if (fd != STDOUT_FILENO) {
                // Fermer le descripteur de fichier précédent s'il n'était pas la sortie standard
                close(fd);
            }
            fd = fd_temp;  // Utilisez le nouveau descripteur de fichier pour la prochaine commande
        }
    }

    // Redirect output to the last file descriptor and execute the command
    if (fd != STDOUT_FILENO) {
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
    return commande_externe(tab[0], lJobs);
}