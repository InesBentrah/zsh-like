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
//
listeMaj *lMaj;

int main() {
  printf("Bienvenue sur jsh \n");
  rl_outstream = stderr;

  lJobs = creationListe();
  lMaj = creationMJ();
  // On ajoute +30 car sinon on tombe dans un cas de invalid write dû à la taille donnée au malloc
  chemin_courant = (char *) malloc((MAX_CHAR + 30) * sizeof(char));
  adressePrompt(chemin_courant, lJobs -> surveilleJob);
  
  // Début de la boucle affectuant lecture et écriture du prompt
  while((ligne = readline(chemin_courant)) != NULL){
    if(lJobs -> surveilleJob > 0) miseAJour(lJobs, lMaj);
    // Afin de retrouver la ligne de commande dans l'historique sans aucun problème ni modification, on en fait un strdup
    char *ligneTmp = strdup(ligne);
    int tmp = 0;
   
    // on testera d'abord s'il y a redirection (à faire)
    if((tmp = commande_interne(ligne, &res, end, lJobs)) == 1)
        res = commande_externe(ligneTmp, lJobs, lMaj);   
    else if(tmp == -1) break;

    update(lMaj, lJobs);
    add_history(ligneTmp);
    free(ligneTmp);
    free(lMaj);
    lMaj = creationMJ();

    // On met à jour le prompt à ce moment afin de récuperer le nouveau nombre de jobs
    adressePrompt(chemin_courant, lJobs -> surveilleJob);
    free(ligne);
  }

  // La combinaison CTRL+D a été appuyée
  if(ligne == NULL) sprintf(end, "%d", res);

  free(ligne); 
  free(chemin_courant);
  viderListe(lJobs);
  exitCommande(end);
  return 0;
}