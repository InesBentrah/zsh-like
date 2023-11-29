#include "commande.h"

char StockAncienChemin[1024];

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

int commande_externe(char *lignetmp) {
    // Divisez la commande en jetons
    char *cmd = strtok(lignetmp, " ");
    char *args[1024];
    int i = 0;
    while (cmd != NULL) {
        args[i++] = cmd;
        cmd = strtok(NULL, " ");
    }
    args[i] = NULL;
    char *keyword = args[0];

    pid_t pid = fork();

    if (pid < 0) {
        // Échec du fork
        fprintf(stderr, "Échec du fork\n");
        return 1;
    }

    if (pid == 0) {
        // Ceci est le processus enfant
         if (execvp(keyword, args) < 0) {
            // Échec de execvp
            fprintf(stderr, "commande inconnue\n");
            exit(1);
        }
    } else {
        int enfant;
        wait(&enfant);
        //On recupere la valeur de sortie du processus enfant s'il s'est finit correctement
        if (WIFEXITED(enfant)) return WEXITSTATUS(enfant);
        else {
            printf("erreur de fermeture du processus enfant.\n");
            return 1;
        }
    }
    return 1;
}