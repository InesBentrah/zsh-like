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
int nbrArguments(char *test, int val){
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

  if(cpt == val) return 0;
  else{
    printf("Le nombre d'arguments donnés est invalide !\n");
    return 1;
  }
}

int transformerStringEnInt(char* a){
    int result = 0;
    for(int i=0; i<strlen(a); i++){
        result = result * 10 + (a[i] - '0');
    }
    return result;
}

char **extract_red(char *ligne){
    char **res = malloc(100 * sizeof(char *));

    for (int i = 0; i < 100; i++) {
        res[i] = malloc(512 * sizeof(char));
        memset(res[i], '\0', 512);
    }

    char *red[7] = {">", ">>", "<", "2>", "2>|", "2>>", ">|"};
    char *ligneTmp = strdup(ligne);

    char *divisions = strtok(ligneTmp, " ");
    int cpt = 0;

    while(divisions != NULL){
        for(int i = 0; i < 7; i++){
            if(strcmp(divisions, red[i]) == 0){
                cpt++;
                strcpy(res[cpt++], divisions);
                divisions = strtok(NULL, " ");
                break;
            }
        }

        if(res[cpt][0] == '\0'){
            strcpy(res[cpt], divisions);
        }else{
            strcat(res[cpt], " ");
            strcat(res[cpt], divisions);
        }

        divisions = strtok(NULL, " ");
    }
    int index = ++cpt;
    free(res[index]);//!!!!n'oublie pas de free
    res[index] = NULL;
    free(ligneTmp);

    return res;
}

void freeTab(char** tab){
    for(int i= 0; i< 100; i++){
        if(tab[i] != NULL){
            free(tab[i]);
            tab[i] = NULL;
        }
    }
    free(tab);
    tab = NULL;
}

void ignSignaux(struct sigaction act) {
    act.sa_handler = SIG_IGN;

    sigaction(SIGINT, &act, NULL);
    sigaction(SIGTERM, &act, NULL);
    sigaction(SIGTTIN, &act, NULL);
    sigaction(SIGQUIT, &act, NULL);
    sigaction(SIGTTOU, &act, NULL);
    sigaction(SIGTSTP, &act, NULL);
}

void dftSignaux(struct sigaction act){
    act.sa_handler = SIG_DFL;

    sigaction(SIGINT, &act, NULL);
    sigaction(SIGTERM, &act, NULL);
    sigaction(SIGTTIN, &act, NULL);
    sigaction(SIGQUIT, &act, NULL);
    sigaction(SIGTTOU, &act, NULL);
    sigaction(SIGTSTP, &act, NULL);
}