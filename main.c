#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>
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

char** tab = NULL;

int main() {
  printf("Bienvenue sur jsh \n");
  rl_outstream = stderr;

  struct sigaction act = { 0 };
  ignSignaux(act);
  lJobs = creationListe();

  // On ajoute +30 car sinon on tombe dans un cas de invalid write dû à la taille donnée au malloc
  chemin_courant = (char *) malloc((MAX_CHAR + 30) * sizeof(char));
  adressePrompt(chemin_courant, lJobs -> surveilleJob);
  
  // Début de la boucle affectuant lecture et écriture du prompt
  while((ligne = readline(chemin_courant)) != NULL){
    // Afin de retrouver la ligne de commande dans l'historique sans aucun problème ni modification, on en fait un strdup
    char *ligneTmp = strdup(ligne);

    int tmp = 0;
    tab = extract_red(ligneTmp);

    int len = 0;
    for(int i = 0; tab[i] != NULL; i++) len += 1;

    if(tab[1] != NULL){
      // printf("tab[0] = %s main", tab[0]);
      res = redirection(tab, len, &res, end, lJobs, act);
      // printf("reidrection -> tmp = %i\n", tmp);
      if(strcmp(tab[0], "exit") == 0) break; 
    }else{
      
      // on testera d'abord s'il y a redirection ( a faire)
      if((tmp = commande_interne(ligne, &res, end, lJobs, act)) == 1)
          res = commande_externe(ligneTmp, lJobs, act); 
      else if(tmp == -1){
        freeTab(tab);
        break;
      }
    }

    freeTab(tab);
    add_history(ligneTmp);
    free(ligneTmp);

    // On met à jour le prompt à ce moment afin de récuperer le nouveau nombre de jobs
    adressePrompt(chemin_courant, lJobs -> surveilleJob);
    free(ligne);

    tab = NULL;
    miseAJour(lJobs, 0);
  }

  // La combinaison CTRL+D a été appuyée
  if(ligne == NULL) sprintf(end, "%d", res);

  free(ligne); 
  free(chemin_courant);
  viderListe(lJobs);
  exitCommande(end);
  return 0;
}