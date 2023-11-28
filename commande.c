#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "commande.h"
#include "aux.h"

char StockAncienChemin[1024];

int pwd(){
    char chemin[1025];
    assert(chemin);
    if(getcwd(chemin,1024)== NULL){
        fprintf(stderr, "Erreur sur getcwd\n");
        return 1;
    }
    
    printf("%s\n",chemin);
    //free(chemin);
    return 0;
}

int exitCommande(char* a){
    int result = transformerStringEnInt(a);

    if(result == 0){
        printf("Au revoir\n");
        exit(0);
    }else{
        printf("Au revoir\n");
        exit(result);
    }
}

int cd(char* ref){
    //pour stocker le chemin courant
    char cheminCourant[1025];

    assert(cheminCourant);

    if(strcmp(ref,"")== 0){
        if(getcwd(StockAncienChemin,1024) == NULL){
            printf("erreur lors du getcwd de cd rien\n");
            return 1;
        }else{
            if(chdir(getenv("HOME")) != 0){
                printf("erreur lors du chdir de cd rien\n");
                return 1;
            }
        }
    
    }else if(strcmp(ref,"-") == 0){
        //faut stocker le dernier chemin ou on était et faire un chdir apres
        if(getcwd(cheminCourant,1024) == NULL){
            printf("erreur lors du getcwd de cd -\n");
            return 1;
        }else{
            if(chdir(StockAncienChemin) != 0){
                printf("erreur lors du chdir de cd rien\n");
                return 1;
            }else{
                strcpy(StockAncienChemin,cheminCourant);
            }
        }

    }else{
        if(getcwd(StockAncienChemin,1024) == NULL){
            printf("erreur lors du getcwd de cd ref\n");
            return 1;
        }else{
            if(chdir(ref) != 0){
                printf("erreur lors du chdir de cd ref\n");
                return 1;
            }
        }
    }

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