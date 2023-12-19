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
    char *ligne = strdup(lignetmp);//on duplique la ligne pour pouvoir la free après

    // Divisez la commande en jetons
    char *cmd = strtok(lignetmp, " ");
    char *args[1024];
    int i = 0;
    while (cmd != NULL) {
        args[i++] = cmd;
        cmd = strtok(NULL, " ");
    }
    args[i] = NULL;

    // Vérifiez si la commande doit s'exécuter en arrière-plan
    if (strcmp(args[i - 1], "&") == 0) {
        arrierePlan = 1;
        args[i - 1] = NULL;
    }

    char *keyword = args[0];

    pid_t pid = fork();

    if (pid < 0) {
        // Échec du fork
        fprintf(stderr, "Échec du fork\n");
        free(ligne); // Free the allocated memory for ligne
        return 1;
    }else if (pid == 0) {
        // Ceci est le processus enfant
        if (execvp(keyword, args) < 0) {
            // Échec de execvp
            fprintf(stderr, "commande inconnue\n");
            exit(1);
        }
    } else {
        if(arrierePlan == 0){  // Si le processus doit s'exécuter en arrière-plan, on ne l'ajoute pas à la liste des jobs
            int enfant;
            wait(&enfant);
            //On recupere la valeur de sortie du processus enfant s'il s'est finit correctement
            if (WIFEXITED(enfant)) {
                free(ligne); // Free the allocated memory for ligne
                return WEXITSTATUS(enfant);
            }
            else {
                printf("erreur de fermeture du processus enfant.\n");
                free(ligne); // Free the allocated memory for ligne
                return 1;
            }
        }
        else {
            // On ajoute le processus à la liste des jobs
            Job *job = creationJob(lJobs->nbrJobs + 1, pid, strtok(ligne, "&"));
            ajoutJobs(lJobs, job);
            updateEtatJobs(job, 0);// 0 = "done"
            free(ligne);
            free(lignetmp); // Free the allocated memory for lignetmp

            return 0;
        }
    }

    free(lignetmp); // Free the allocated memory for lignetmp

    return 1;
}

//vois si creer deux fonction distinctes pour jobs actifs, processus et jobs perso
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

        affichageJob(lJobs -> liste[id], 0);

    // si option ='-t', alors continue si option = NULL continue sur les autres conditions
    }else if(option == NULL){
        for(int i = 1; i < lJobs -> nbrJobs + 1; ++i){
            affichageJob(lJobs -> liste[i], 0);
        }
        
    }else if(strcmp(option, "-t") == 0){
        // On lance une boucle qui nous affichera tout les jobs
        for(int i = 1; i < lJobs -> nbrJobs + 1; ++i){
            affichageJob(lJobs -> liste[i], 1);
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
        printf("Le signal a envoyé n'existe pas !\n");
        return 1;
    }

    int sigBis = (sig == -1) ? SIGTERM : sig;

    // sinon if id[0] == % alors c'est un job sinon c'est un processus
    if (id[0] == '%') {
        int NbrId = atoi(id + 1);

        // Le numero de job donné est incorrect
        if (NbrId < 1 || NbrId > lJobs->nbrJobs) {
            printf("L'identifiant de job donné est incorrect!\n");
            return 1;
        }

        pid_t gidProc = lJobs -> liste[NbrId] -> gidProc;

        // on envoie le signal au processus du job NbrId
        if (kill(gidProc, sigBis) == -1) {
            printf("L'appel à kill a échoué !\n");
            return 1;
        }

        // On met a jour l'etat du job
        updateEtatJobs(lJobs->liste[NbrId], sigBis);

    } else {
        // On est dans le cas où l'identifiant passé en argument est le pid d'un processus
        int idProcessus = atoi(id);
        if(kill(idProcessus, sigBis) == -1){
            printf("L'appel à kill a échoué !\n");
            return 1;
        }

        // On met a jour l'etat du job (si le processus corrrspond à un job)
        int tmp = getJob(lJobs, idProcessus);
        if(tmp != -1) updateEtatJobs(lJobs->liste[tmp], sigBis);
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
                updateEtatJobs(lJobs->liste[job_id], 0); // 0 = "done"
            }
        }
    }
}