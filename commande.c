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
    char* chemin = malloc(1024*sizeof(char));
    assert(chemin);
    if(getcwd(chemin,1024)== NULL){
        fprintf(stderr, "Erreur sur getcwd\n");
        return 1;
    }
    
    printf("%s\n",chemin);
    free(chemin);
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
    char* cheminCourant = malloc(1024*sizeof(char));

    assert(cheminCourant);

    if(strcmp(ref,"")== 0){
        if(getcwd(StockAncienChemin,1024) == NULL){
            free(cheminCourant);
            printf("erreur lors du getcwd de cd rien\n");
            return 1;
        }else{
            if(chdir(getenv("HOME")) != 0){
                free(cheminCourant);
                printf("erreur lors du chdir de cd rien\n");
                return 1;
            }
        }
    
    }else if(strcmp(ref,"-") == 0){
        //faut stocker le dernier chemin ou on était et faire un chdir apres
        if(getcwd(cheminCourant,1024) == NULL){
            free(cheminCourant);
            printf("erreur lors du getcwd de cd -\n");
            return 1;
        }else{
            if(chdir(StockAncienChemin) != 0){
                free(cheminCourant);
                printf("erreur lors du chdir de cd rien\n");
                return 1;
            }else{
                strcpy(StockAncienChemin,cheminCourant);
            }
        }

    }else{
        if(getcwd(StockAncienChemin,1024) == NULL){
            free(cheminCourant);
            printf("erreur lors du getcwd de cd ref\n");
            return 1;
        }else{
            if(chdir(ref) != 0){
                free(cheminCourant);
                printf("erreur lors du chdir de cd ref\n");
                return 1;
            }
        }
    }

    free(cheminCourant);
    return 0;

    
}

int commande_externe(char *lignetmp) {
    int res=0;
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
        res=execvp(keyword, args) ;
        if (res< 0) {
            // Échec de execvp
            fprintf(stderr, "commande inconnue\n");
            exit(1);
        }
    } else {
        // Ceci est le processus parent
        wait(NULL);
    }
    return res;
}