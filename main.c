#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/wait.h>
#include "commande.h"

// Cette chaîne de charactères contiendra le répertoire courant
char *chemin_courant = NULL;
// Cette chaîne de charactères contiendra la ligne qu'affichera le readline
char *ligne = NULL;
// On stockera la valeur qui sera renvoyer quand on appelera la valeur '?'
int res = 0; 
// On crée une varible chaine de caractères afin de déterminer l'argument du exit
char end[100];
// Cette variable correspondra à la liste de jobs
listeJobs *lJobs;


int main() {
  printf("Bienvenue sur jsh \n");
  rl_outstream = stderr;

 
  lJobs = creationListe();
  // On ajoute +30 car sinon on tombe dans un cas de invalid write dû à la taille donnée au malloc
  chemin_courant = (char *) malloc((MAX_CHAR + 30) * sizeof(char));
  adressePrompt(chemin_courant, lJobs -> surveilleJob);


  // Définition du traitement du signal SIGCHLD
  struct sigaction sa;
  memset(&sa, 0, sizeof(sa));  // Utilisez memset pour initialiser la structure
  sa.sa_handler = sigchld_handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = SA_RESTART;
  if (sigaction(SIGCHLD, &sa, NULL) == -1) {
      perror("sigaction");
      exit(EXIT_FAILURE);
  }
  
  // Début de la boucle affectuant lecture et écriture du prompt
  while(true){

    if((ligne = readline(chemin_courant)) != NULL){
      // Afin de retrouver la ligne de commande dans l'historique sans aucun problème ni modification, on en fait un strdup
      char *ligneTmp = strdup(ligne);
      char *args = strtok(ligne, " ");
      int x = lJobs -> surveilleJob;

      char c = ' ';

      if(args != NULL) {
        if(strcmp(args, "cd") == 0){
          if((args = strtok(NULL, " ")) == NULL){
            // il n'y a pas d'arguments donc retour à la racine
            res = cd("");

          }else if(nbrArguments(ligneTmp) == 2){
            res = cd(args);

          }
        }else if(strcmp(args, "pwd") == 0){
          if(nbrArguments(ligneTmp) == 1) res = pwd();

        }else if(strcmp(args, "?") == 0){
          if(nbrArguments(ligneTmp) == 1) printf("%d\n", res);
          res = 0; 

        }else if(strcmp(args, "exit") == 0){
          // On doit verifier si jobs == 0 sinon impossible
           if((lJobs -> surveilleJob) != 0){
            res = forcerExit();
            if(res == 0){
              // l'utilisateur a demander à forcer la fermeture de jsh
              snprintf(end, 2, "%d", res);
              break;
            }
          } else if((args = strtok(NULL, " ")) == NULL || args[0] == '\0'){  
            // On convertit la valeur de res en chaine de caractères
            snprintf(end, 100, "%d", res);
            break;

          } else if(nbrArguments(ligneTmp) == 2){
            strncpy(end, args, sizeof(end) - 1);
            end[sizeof(end) - 1] = '\0';

            break;
          }

        }else if(strcmp(args, "jobs") == 0){
          if((args = strtok(NULL, " ")) != NULL){
            char *args2 = strtok(NULL, " ");

            if(args[0] == '-') res = afficheJobs(lJobs, args, args2);
            else res = afficheJobs(lJobs, NULL, args);

          }else res = afficheJobs(lJobs, NULL, NULL);

        }else if(strcmp(args, "kill") == 0){
            if((args = strtok(NULL, " ")) != NULL){

              if(args[0] == '%') res = killC(lJobs, -1, args);
              else if(args[0] == '-'){
                res = killC(lJobs, atoi(args), strtok(NULL, " "));
              }else{
                res = killC(lJobs, -1, args);
              }

            }

        } else {
          // On creera un job
          char *tmp = strdup(ligneTmp);
          char **tab = extract_red(tmp);

          c = tab[0][0];
          if(tab[1] == NULL) res = commande_externe(tmp, lJobs);
          else res = redirection(tab, 200, lJobs);
          for(int i = 0; tab[i] != NULL; i++) free(tab[i]);

          free(tab);
          free(tmp);

        }
      }
      add_history(ligneTmp);
      free(ligneTmp);

      if(x == (lJobs -> nbrJobs) && c == '.') {
        miseAJour(lJobs);
        afficheJobs(lJobs, NULL, NULL);
      }

      //miseAJour(lJobs);
      // On met à jour le prompt à ce moment afin de récuperer le nouveau nombre de jobs
      adressePrompt(chemin_courant, lJobs -> surveilleJob);
    }else{
      // La combinaison CTRL+D a été appuyée
      sprintf(end, "%d", res);
      break;
    }

    free(ligne);
  }

  free(ligne); 
  free(chemin_courant);
  viderListe(lJobs);
  exitCommande(end);
  return 0;
}