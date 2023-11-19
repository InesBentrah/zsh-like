#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <string.h>
#include <unistd.h>
#include "commande.h"

// On définit ici la valeur maximale de characteres du prompt
# define MAX_CHAR 30

// Cette chaîne de charactères contiendra le repertoire courant
char *chemin_courant = NULL;
// Cette chaîne de charactères contiendra la ligne qu'affichera le readline
char *ligne = NULL;
// On stockera la valeur qui sera renvoyer quand on appelera la valeur '?'
int res = 0; 

// Fonction qui renvoie le nouveau contenu de chemin_courant modifié afin de respecter MAX_CHAR
void adressePrompt() {
    char *buf = (char *) malloc(1024 * sizeof(char));
    if (getcwd(buf, 1024) != NULL) {
        size_t len = strlen(buf);

        if(len + 1 >= MAX_CHAR) {
            // découpage de la chaine de charactères pour faire apparaître moins de 30 caractères
            char *trimmed = strdup(buf + len - (MAX_CHAR - 8));
            strcat(chemin_courant, "\001\033[33m\002"); // les couleurs ne fonctionnent pas
            strcpy(chemin_courant, "...");
            strcat(chemin_courant, trimmed);
            
            // ajouter le crochet processus devant le contenu de chemin_courant
            fprintf(stderr, chemin_courant);
            free(trimmed);
        }else{
            strcpy(chemin_courant, buf);
        }

        free(buf);
    }else{
        perror("Problème lors de l'appel de getcwd\n");
        free(buf);
        exit(1);
    }
}


// Calcul du nombre d'arguments afin de sortir un message d'erreur au besoin
int nbrArguments(char *test, int res){
  int cpt = 0;
  char *pos = test;

  while(*pos == ' ') pos++;
  while (*pos != '\0') {
    // Si l'on tombe sur un charactère qui n'est ni ' ' ni '\0', ca veut dire que l'on a un argument
    while (*pos != ' ' && *pos != '\0') pos++;
    // On tombe sur la fin d'un argument, donc on incrémente le compteur
    cpt++;
    // Ignorer les espaces entre les deux arguments
    while (*pos == ' ') pos++;
  }

  if(cpt == res) return 1;
  else{
    fprintf(stderr, "Le nombre d'arguments donnés est invalide\n");
    return 0;
  }
}

int main() {
    printf("Bienvenue sur jsh \n");
    rl_outstream = stderr;

    chemin_courant = (char *) malloc(MAX_CHAR * sizeof(char));
    adressePrompt();
    char tmp[MAX_CHAR];

    strcat(tmp, "\001\033[36m$\002\033[00m "); 

    // Début de la boucle affectuant lecture et écriture du prompt
    while((ligne = readline(tmp)) != NULL){
      char *ligneTmp = strdup(ligne);
      char *args = strtok(ligne, " ");

      if(args != NULL) {
        if(strcmp(args, "cd") == 0){
          if(nbrArguments(ligneTmp, 2) == 1){
            // res = cd (chemin_courant, strtok(NULL, " "));
            // modifier la valeur de chemin_courant avec un appel a pwd
            // stocker le resultat de cet appel dans une variable
            printf("cd\n");
          }else res = 1;

        }else if(strcmp(args, "pwd") == 0){
          if(nbrArguments(ligneTmp, 1) == 1) res = pwd();

        }else if(strcmp(args, "?") == 0){
          if(nbrArguments(ligneTmp, 1) == 1) printf("%d\n", res);

        }else if(strcmp(args, "exit\0") == 0){
          exit(res);

        }else if(strcmp(args, "exit") == 0){
          if(nbrArguments(ligneTmp, 2) == 1){
            free(ligne);
            free(chemin_courant);
            res = exitCommande(strtok(NULL, " "));
          }

        }else{
            // voir pour les fonctions externes simples (?)
            printf("inconnu\n");

        }
        
        // Utilisation de strdup() car possibilité de problème d'accès à cause de la ligne suivante (donc du free)
        add_history(strdup(ligne));
        free(ligne);
        free(ligneTmp);

        adressePrompt();
      }
    }

    free(chemin_courant);
    return 0;
}