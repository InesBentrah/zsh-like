#include "auxJobs.h"

// Fonction permettant de créer un job
Job *creationJob(int nb, int pid, char *cmd){
  Job *job = malloc(sizeof(Job));

  if(job == NULL){
    printf("Erreur lors de la creation du job !\n");
    return NULL;
  }

  job -> id = nb;
  job -> gidProc = pid;
  memset(job -> tabProc, -1, sizeof(job -> tabProc));
  job -> etatJob = Running;
  strcpy(job -> cmds, cmd);

  if((strcmp(job -> cmds, cmd)) != 0){
    printf("Erreur lors de la creation du job !\n");
    free(job);
    return NULL;
  }

  return job;
}

// Creation de la liste stockant touts les jobs existants
listeJobs *creationListe(){
  listeJobs *lJobs = malloc(sizeof(listeJobs));

  if(lJobs == NULL){
    printf("Erreur lors de la création de la liste de Jobs !\n");
    return NULL;
  }

  // On fixe une limite de 512 jobs
  for(int i = 0; i < 512; ++i) lJobs -> liste[i] = NULL;
  lJobs -> surveilleJob = 0;
  lJobs -> nbrJobs = 0;

  return lJobs;
}

// Cette fonction permet d'ajouter un job à la liste de jobs existant
void ajoutJobs(listeJobs *lJobs, Job *job){
  if(lJobs == NULL){
    printf("La liste de Jobs est NULL !\n");
    return;
  }

  if(lJobs -> nbrJobs < 512){
    lJobs -> nbrJobs++;
    lJobs -> surveilleJob++;
    lJobs -> liste[lJobs -> nbrJobs] = job;
  }else{
    printf("Limite de jobs atteinte !\n");
    free(job);
  }
}

// Fonction qui permet de supprimer le dernier job ajouté
void supressionDJob(listeJobs *lJobs) {
    if (lJobs == NULL) {
        printf("La liste de Jobs est NULL !\n");
        return;
    }

    if (lJobs -> nbrJobs > 0) {
        lJobs -> nbrJobs--;
        lJobs -> surveilleJob--;
        free(lJobs -> liste[lJobs -> nbrJobs + 1]); 
        lJobs -> liste[lJobs -> nbrJobs + 1] = NULL;
    } else {
        printf("Limite de jobs atteinte !\n");
    }
}


int ajoutProcJob(Job *job, pid_t proc) {
  // On vérifie que le processus existe
  if (kill(proc, 0) == -1) {
    perror("Le processus n'existe pas");
    return 1;
  }
  // On ajoute le processus à tabProc
  for(int i = 0; i < 512; i++){
    if(job -> tabProc[i] == -1){
      job -> tabProc[i] = proc;
      break;
    }
  }

  // On redefinit l'id de groupe proc du processus avec celui du job
  if (setpgid(proc, job -> gidProc) == -1) {
    perror("Erreur lors de la définition du groupe de processus du nouveau processus");
    return 1;
  }

  return 0;
}

// Cette fonction renvoie la chaine de characteres correspondant à l'état en paramètre
char *etatToChar(etat etat){
  switch(etat){
    case Stopped: return "Stopped";
    case Killed: return "Killed";
    case Done: return "Done";
    case Detached: return "Detached";
    case Running: return "Running";
    default: return NULL;
  }
}

// Fonction qui permet de nettoyer la memoire alloué lors de la création des jobs et de la liste de jobs
void viderListe(listeJobs *lJobs){
  for(int i = 1; i < lJobs -> nbrJobs + 1; i++)
   free(lJobs -> liste[i]);

  free(lJobs);
}

// Affichge du job donné en paramètre, et la valeur donné en argument correspond à si l'affichage donné doit être l'arborescence
void affichageJob(Job *job, int x, int fonction){
  if(x == 0 && fonction == 0){
    // Affichage simple de touts les jobs sans l'appel de jobs
    fprintf(stderr, "[%i] %i %s %s\n", job -> id, job -> gidProc, etatToChar(job -> etatJob), job -> cmds);
  }else if(x == 0 && fonction == 1){
    // Affichage simple de touts les jobs avec l'appel de jobs
    printf("[%i] %i %s %s\n", job -> id, job -> gidProc, etatToChar(job -> etatJob), job -> cmds);
  }else{
    // Affichage de toute l'arborescence de touts les jobs
    printf("Option -t pas encore dispo\n");
  }
}

// Fonction qui renvoie l'id du job correspondant au numéro de processus
int getJob(listeJobs *lJobs, int pid){
  for(int i = 1; i < lJobs -> nbrJobs + 1; i++){
    if(lJobs -> liste[i] -> gidProc == pid) return i;
  } 
  // On renvoie -1 si l'id de processus ne correspond a aucun job
  return -1;
}

void supprimerJob(listeJobs *lJobs, Job *job) {
    if (lJobs == NULL || job == NULL) {
        printf("Liste de jobs ou job NULL.\n");
        return;
    }
    for (int i = 1; i <= lJobs->nbrJobs; i++) {
      if (lJobs->liste[i] == job) {
        // Job trouvé, procéder à la suppression
        free(lJobs -> liste[i]);
        lJobs -> liste[i] = NULL;

        // Décaler les jobs suivants vers la gauche pour remplir le vide
        for (int j = i; j < lJobs -> nbrJobs; j++) {
          lJobs->liste[j] = lJobs->liste[j + 1];
          if (lJobs->liste[j] != NULL) {
              lJobs->liste[j]->id = j;
          }
        } 

        lJobs -> liste[lJobs -> nbrJobs] = NULL; 
        lJobs -> nbrJobs--;
        lJobs -> surveilleJob--;
      }
    }

    return;

}

// Mise a jour de touts les jobs de la liste de Jobs 
int miseAJour(listeJobs *lJobs, int x){
  if (lJobs -> nbrJobs > 0) {
    for (int i = 1; i <= lJobs -> nbrJobs; i++) {
      if (lJobs -> liste[i] != NULL && lJobs -> liste[i] -> etatJob == Running) {
        int enfant;
        pid_t res = waitpid(lJobs -> liste[i] -> gidProc, &enfant, WNOHANG | WUNTRACED | WCONTINUED);

        if (res == -1) {
          perror("waitpid");
          return 1;

        } else if (res != 0) {
          if (WIFEXITED(enfant)) {
            lJobs -> liste[i] -> etatJob = Done;
            if(x == 0){
              //fprintf(stderr, "Affichage de Done par miseAJour\n");
              lJobs -> surveilleJob--;
              affichageJob(lJobs -> liste[i], 0, 0);
            }
            //supprimerJob(lJobs, lJobs -> liste[i]); // ***

          } else if (WIFSIGNALED(enfant)) {
            lJobs -> liste[i] -> etatJob = Killed;
            if(x == 0){
              affichageJob(lJobs -> liste[i], 0, 0);
              lJobs -> surveilleJob--;
            }
            //supprimerJob(lJobs, lJobs -> liste[i]); // ***

          } else if (WIFSTOPPED(enfant)) {
            lJobs -> liste[i] -> etatJob = Stopped;
            affichageJob(lJobs -> liste[i], 0, 0);

          } else if (WIFCONTINUED(enfant)) {
            // Le job a été repris avec SIGCONT
            lJobs -> liste[i] -> etatJob = Running;
            affichageJob(lJobs -> liste[i], 0, 0);

          }
        }
      } else if (lJobs -> liste[i] != NULL && lJobs -> liste[i] -> etatJob == Stopped) {
        int enfant;
        pid_t res = waitpid(lJobs -> liste[i] -> gidProc, &enfant, WNOHANG | WUNTRACED | WCONTINUED);
        if (res == -1) {
          perror("waitpid");
          return 1;
        } else if(res != 0){
          if(WIFCONTINUED(enfant)) {
            // Le job a été repris avec SIGCONT
            lJobs -> liste[i] -> etatJob = Running;
            affichageJob(lJobs -> liste[i], 0, 0);
          }else if (WIFSIGNALED(enfant)) {
            lJobs -> liste[i] -> etatJob = Killed;
            if(x == 0){
              lJobs -> surveilleJob--;
              affichageJob(lJobs -> liste[i], 0, 0); // pas sur pour lui placer un x == 0
            }
            //suppressionJob(&lJobs, lJobs -> liste[i]); // ***
          }
        }
      }
    }
  }
  return 0;
}

int miseAJourSupp(listeJobs *lJobs, int x){
  if (lJobs -> nbrJobs > 0) {
    for (int i = 1; i <= lJobs -> nbrJobs; i++) {
      if (lJobs -> liste[i] != NULL && lJobs -> liste[i] -> etatJob == Running) {
        int enfant;
        pid_t res = waitpid(lJobs -> liste[i] -> gidProc, &enfant, WNOHANG | WUNTRACED | WCONTINUED);

        if (res == -1) {
          perror("waitpid");
          return 1;

        } else if (res != 0) {
          if (WIFEXITED(enfant)) {
            lJobs -> liste[i] -> etatJob = Done;
            affichageJob(lJobs -> liste[i], 0, 1);
            supprimerJob(lJobs, lJobs -> liste[i]);


          } else if (WIFSIGNALED(enfant)) {
            lJobs -> liste[i] -> etatJob = Killed;
            affichageJob(lJobs -> liste[i], 0, 1);
            supprimerJob(lJobs, lJobs -> liste[i]);
            
          }
        }
      } else if (lJobs -> liste[i] != NULL && lJobs -> liste[i] -> etatJob == Stopped) {
        int enfant;
        pid_t res = waitpid(lJobs -> liste[i] -> gidProc, &enfant, WNOHANG | WUNTRACED | WCONTINUED);
        if (res == -1) {
          perror("waitpid");
          return 1;
        } else if(res != 0){
          if (WIFSIGNALED(enfant)) {
            lJobs -> liste[i] -> etatJob = Killed;
            affichageJob(lJobs -> liste[i], 0, 1); // pas sur pour lui placer un x == 0
            supprimerJob(lJobs, lJobs -> liste[i]);
          }
        }
      }
    }
  }
  return 0;
}

Job* findJobById(listeJobs *lJobs, int jobId) {
    for (int i = 0; i < lJobs->surveilleJob; i++) {
        if (lJobs->liste[i]!=NULL &&lJobs->liste[i]->id == jobId) {
            return lJobs->liste[i];
        }
    }
    return NULL;
}