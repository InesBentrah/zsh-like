#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int commande_externe(char *lignetmp) {
    // Divisez la commande en jetons
    char *cmd = strtok(lignetmp, " ");
    char *args[1024];
    int i = 0;
    while (cmd != NULL) {
        args[i++] = cmd;
        cmd = strtok(NULL, " ");
    }
    args[i] = NULL;
    char *keyword = args[0];

    pid_t pid = fork();

    if (pid < 0) {
        // Échec du fork
        fprintf(stderr, "Échec du fork\n");
        return 1;
    }

    if (pid == 0) {
        // Ceci est le processus enfant
         if (execvp(keyword, args) < 0) {
            // Échec de execvp
            fprintf(stderr, "commande inconnue\n");
            exit(1);
        }
    } else {
        int enfant;
        wait(&enfant);
        //On recupere la valeur de sortie du processus enfant s'il s'est finit correctement
        if (WIFEXITED(enfant)) return WEXITSTATUS(enfant);
        else {
            printf("erreur de fermeture du processus enfant.\n");
            return 1;
        }
    }
    return 1;
}

char **extract_red(char *ligne){
    char **tab = malloc(200 * sizeof(char *));
    int i = 0;
    char *tmp = NULL;
    if(ligne == NULL || tab == NULL){
        printf("-> erreur");
        return NULL;
    }

    char *tmpLigne = strdup(ligne);
    if(tmpLigne == NULL){
        printf("--> erreur");
        return NULL;
    }

    char *recherche = strtok(tmpLigne, " ");
    while(recherche != NULL){
        if(strcmp(recherche, ">") == 0 || strcmp(recherche, ">>") == 0 || strcmp(recherche, "<") == 0 || strcmp(recherche, "2>") == 0 || strcmp(recherche, "2>|") == 0 || strcmp(recherche, "2>>") == 0 || strcmp(recherche, ">|") == 0 || strcmp(recherche, "|") == 0){
            if(tmp != NULL){
                tab[i++] = strdup(tmp);
                free(tmp);
                tmp = NULL;
            }
            tab[i++] = strdup(recherche);
        }else{
            if(tmp == NULL){
                tmp = strdup(recherche);
            }else{
                tmp = realloc(tmp, strlen(tmp) + strlen(recherche) + 2);
                strcat(tmp, " ");
                strcat(tmp, recherche);
            }
        }

        recherche = strtok(NULL, " ");
    }

    if(tmp != NULL){
        tab[i++] = strdup(tmp);
        free(tmp);
    }

    return tab;
}


void redirection(char** tab, int taille) {
    int fd = STDOUT_FILENO;  // Initialisé à la sortie standard
    int fd_temp;

    for (int i = 1; i < taille; i += 2) {
        if(tab[i]!=NULL){
            if(strcmp(tab[i],"<")==0){
                fd_temp = open(tab[i+1], O_RDONLY);
                dup2(fd_temp, 0);
            } else if(strcmp(tab[i],">")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_EXCL, 0644);
                dup2(fd_temp, 1);
            } else if(strcmp(tab[i],">|")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
                dup2(fd_temp, 1);
            } else if(strcmp(tab[i],">>")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_APPEND, 0644);
                dup2(fd_temp, 1);
            } else if(strcmp(tab[i],"2>")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_EXCL, 0644);
                dup2(fd_temp, 2);
            } else if(strcmp(tab[i],"2>|")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
                dup2(fd_temp, 2);
            } else if(strcmp(tab[i],"2>>")==0){
                fd_temp = open(tab[i+1], O_WRONLY | O_CREAT | O_APPEND, 0644);
                dup2(fd_temp, 2);
            } else {
                printf("erreur de redirection: %s\n", tab[i]);
                exit(1);
            }

            if (fd_temp < 0) {
                perror("open");
                exit(1);
            }

            if (fd != STDOUT_FILENO) {
                // Fermer le descripteur de fichier précédent s'il n'était pas la sortie standard
                close(fd);
            }
            fd = fd_temp;  // Utilisez le nouveau descripteur de fichier pour la prochaine commande
        }
    }

    // Redirect output to the last file descriptor and execute the command
    if (fd != STDOUT_FILENO) {
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
    commande_externe(tab[0]);
}


int main(){
    char **tab = extract_red("ls -l >| fic1 >| fic2");//
    // for(int i = 0; i < 200; i++){
    //     if(tab[i] != NULL) {
    //         printf("tab[%i] = %s\n", i, tab[i]);
    //         free(tab[i]);
    //     }
    // }

    

    redirection(tab, 5);

    free(tab);
    return 0;
}
//gcc -o test test.c
//./test