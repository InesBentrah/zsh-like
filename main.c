#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include "commande.h"
#include "aux.h"

// Cette chaîne de charactères contiendra le répertoire courant
char *chemin_courant = NULL;
// Cette chaîne de charactères contiendra la ligne qu'affichera le readline
char *ligne = NULL;
// On stockera la valeur qui sera renvoyer quand on appelera la valeur '?'
int res = 0; 
// On crée une varible chaine de caractères afin de déterminer l'argument du exit
char end[2];

int main() {
  printf("Bienvenue sur jsh \n");
  rl_outstream = stderr;

  // On ajoute +15 car sinon on tombe dans un cas de invalid write dû à la taille donnée au malloc
  chemin_courant = (char *) malloc((MAX_CHAR + 15) * sizeof(char));
  adressePrompt(chemin_courant);

  // Début de la boucle affectuant lecture et écriture du prompt
  while(true){
    if((ligne = readline(chemin_courant)) != NULL){
      // Afin de retrouver la ligne de commande dans l'historique sans aucun problème ni modification, on en fait un strdup
      char *ligneTmp = strdup(ligne);
      char *args = strtok(ligne, " ");

      if(args != NULL) {
        if(strcmp(args, "cd") == 0){
          if((args = strtok(NULL, " ")) == NULL){
            // il n'y a pas d'arguments donc retour à la racine
            res = cd("");
            // modifie la valeur de chemin_courant avec un appel à adressePrompt()
            adressePrompt(chemin_courant);

          }else if(nbrArguments(ligneTmp, 2) == 0){
            res = cd(args);
            adressePrompt(chemin_courant);

          }
        }else if(strcmp(args, "pwd") == 0){
          if(nbrArguments(ligneTmp, 1) == 0) res = pwd();

        }else if(strcmp(args, "?") == 0){
          if(nbrArguments(ligneTmp, 1) == 0) printf("%d\n", res);

        }else if(strcmp(args, "exit") == 0){
          if((args = strtok(NULL, " ")) == NULL ||args[0] == '\0'){  
            // On convertit la valeur de res en chaine de caractères
            snprintf(end, 2, "%d", res);
            break;

          } else if(nbrArguments(ligneTmp, 2) == 0){
            strcpy(end, args);
            break;

          }

        } else {
            // Split the user input into a command and arguments
            char *cmd = strtok(ligne, " ");
            
            // Create an args array
            char *args[10];  // Assume that the user will not enter more than 10 arguments
            args[0] = cmd;
            int i = 1;
            char *arg;
            while ((arg = strtok(NULL, " ")) != NULL) {
                args[i] = arg;
                i++;
            }
            args[i] = NULL;  // The args array must be NULL-terminated

            // Execute the external command
            commande_externe(cmd, args);
        }
      }
      add_history(ligneTmp);
      free(ligne);
      free(ligneTmp);
    }else{
      // La combinaison CTRL+D a été appuyée
      snprintf(end, 2, "%d", 0);
      break;
    }
  }

  free(chemin_courant);
  exitCommande(end);
  return 0;
}