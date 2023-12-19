#include "aux.h"

// Fonction qui renvoie le nouveau contenu de chemin_courant modifié afin de respecter MAX_CHAR
void adressePrompt(char *chemin, int jobs) {
  char buf[1024];

  if (getcwd(buf, 1024) != NULL) {
      size_t len = strlen(buf);

      if(len + 1 >= MAX_CHAR) {
          // découpage de la chaine de charactères pour faire apparaître moins de 30 caractères
          // - 8 pour avoir 22 charactères dans la nouvelle chaine mais garder de la place pour '$', les '...'
          // et l'apparations des crochets avec le nombre de jobs
          char *trimmed = buf + len - (MAX_CHAR - 8);

          sprintf(chemin, "\001\033[32m\002[%d]\001\033[00m\002...", jobs);
          strcat(chemin, trimmed);

      }else{
          sprintf(chemin, "\001\033[32m\002[%d]\001\033[00m\002", jobs);
          strcat(chemin, buf);

      }
      strcat(chemin, "\001\033[36m\002$\001\033[00m\002 "); 

  }else{
    perror("Problème lors de l'appel de getcwd\n");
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

  if(cpt == res) return 0;
  else{
    printf("Le nombre d'arguments donnés est invalide !\n");
    return 1;
  }
}

int transformerStringEnInt(char* a){
    int result = 0;
    for(int i=0; i<strlen(a); i++){
        result = result * 10 + (a[i]-'0');
    }
    return result;
}

int forcerExit(){
  char res[4];

  while(1){
    printf("Des jobs sont en cours d'execution ou suspendus ! Voulez-vous réellement quittez jsh (oui/non) ? ");
    
    if (scanf("%3s", res) != 1) {
      printf("Erreur lors de la lecture de la réponse.\n");
      return 1;
    }

    if(strcmp(res, "oui") == 0) return 0;
    else if(strcmp(res, "non") == 0) return 1;
    else {
      printf("Réponse non valide !\n");
      int x;
      while ((x = getchar()) != '\n' && x != EOF);
    }
  }

  return 1;
}



