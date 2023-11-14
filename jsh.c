#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>
#include "jsh.h"
#include "commande.h"

#define MAX 30

char buf[MAX];

int main(int argc,char **argv){
    printf("Bienvenue sur jsh \n");

    rl_outstream = stderr;
    char *buffer = malloc(sizeof(char)*1024);
    assert(buffer);
    while(buffer = readline("")){
        if(strncmp(buffer,"pwd",3) == 0){
            pwd();
        
        }else if(strncmp(buffer,"exit",4) == 0){
            exitCommande(buffer);
        }
        // } else if(strncmp(buffer,"?",1) == 0){
        //     lastCommande();
        // }else if(strncmp(buffer,"cd",2) == 0){
        //     cd();
        // }
        
    }
    free(buffer);
    return 0;

   
}