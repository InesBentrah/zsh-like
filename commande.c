#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>
#include "commande.h"

int pwd(){
    char* chemin = malloc(1024*sizeof(char));
    assert(chemin);
    if(getcwd(chemin,1024)== NULL){
        fprintf(stderr, "Erreur sur getcwd\n");
        return 1;
    }
    printf("%s\n",chemin);
    return 0;
}

int transformerStringEnInt(char* a){
    int result = 0;
    for(int i=0; i<strlen(a); i++){
        result = result * 10 + (a[i]-'0');
    }
    return result;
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