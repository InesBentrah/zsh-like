Description du programme :
    On commence par le main.c qui sera le centre de toute l'execution du programme. Dans cette fonction (main), 
    on va commencer par créer des variables qui nous serviront par la suite :
        - chemin_courant(char) : le chemin courant dans le système de fichiers
        - ligne(char) : la ligne qui sera écrite par l'utilisateur
        - res(int) : le resultat de la commande (echec ou succès)
        - end(char) : si jsh est quitter avec une valeur de retour entrer par l'utilisateur, on l aplace dans cette variable
        - listeJob(listeJob) : la liste de job qui sera utilisé par l'utilisateur

    Le traitement de la ligne de commande se fait de la manière suivante :
        1 - On commence par appeler la fonction extract_red pour commencer à découper la ligne
        2 - Si il a presence de redirection (donc tab[1] n'ets pas vide), on appel la fonction de redirection
        3 - Sinon, on appel commande_interne
        4 - Si l'appel échoue (valeur renvoyé est 1), ce n'est pas une commande commande_interne
        5 - On fait donc appel a commande_externe
        6 - On libère la mémoire alloué, met à jour le chemin courant (+ nombres de jobs)
        7 - On met à jour la table de jobs actuelle

    La sortie de jsh se fait de la manière suivante :
        1 - On récupere la valeur entrer lors de l'appel à exit (si il y en a une), ou bien la valeur du dernier appel de fonction
        2 - On libère la mémoire restante (liste de jobs, chemin_courant et la ligne de commande)
        3 - On quitte le programme avec la valeur récupèrer

Structure des fichiers composant jsh :
- jobs.h : 
    - structure Job : 
        dans cette structure, on trouvera les informations sur le job comme :
            - son id
            - son numéro de pid (identifiant processus)
            - un tableau répertoriant tout les processus créer lors de l'exceution de la commande
            - l'état du job
            - la commande à exécuter
    
    - structure listeJob :
        dans cette structure, on trouvera les informations sur la liste de job comme :
            - le nombre de job dans la liste
            - un tableau de job
            - le nombre de jobs surveillé

    - une énumeration pour représenter l'état d'un job :
        - Running : Le job est en cours d'execution
        - Stopped : Le job a reçu un signal le stoppant
        - Detached : Le job a été détaché 
        - Killed : Le job a reçu un signal le tuant
        - Done : Le job a finit la tâche qu'il devait accomplir

- aux.c :
    - adressePrompt(char, int) : 
        fonction qui mettera a jour l'adresse du prompt, qui se trouve dans le premier argument, 
        et completera aussi le nombre de job (presente dans le deuxième argument)
    
    - nbrArguments(char, int) :
        fonction qui renverra le nombre d'arguments dans la commande (le premier argument) et vérifie
        si le nombre d'arguments est correct (le deuxième argument)
        ~> renvoie 0 si le nombre d'arguments est correct, sinon 1

    - transformerStringEnInt(char) :
        fonction qui transforme une chaine de caractère en entier (le premier argument)
        ~> renvoie la valeur transformée

    - extract_red(char) :
        fonction qui découpera commandes et redirections (ex. : "ls -l > fic1" -> {"ls -l", ">", "fic1"})
        ~> renvoie un tableau de char contenant les commandes et redirections

    - freeTab(char) :
        fonction liberant la mémoire allouer par un tableau de extract_red(char)

    - ignSignaux(struct sigaction) :
        fonction qui nous permettera d'ignorer les signaux SIGINT, SIGTERM, SIGTTIN, SIGQUIT, SIGTTOU, SIGTSTP
    
    - dftSignaux(strcut sigaction) :
        fonction qui nous permettera de fixer les comportements par defaut des signaux SIGINT, SIGTERM, SIGTTIN, SIGQUIT, SIGTTOU, SIGTSTP

    - tailleRed(char) :
        fonction qui nous donnera la somme du nolbre de commandes et de redirections
        ~> renvoie la taille

    -isPipe(char) :
        fonction qui verifie s'il y a un pipe dans la ligne de commande (le premier argument)
        ~> renvoie 0 si y a un pipe, 1 sinon

- auxJobs.c :
    - creationJob(int, int, char) :
        fonction qui créer un job
        ~> renvoie le job crée

    - creationListe() :
        fonction qui créer une liste de job
        ~> renvoie la liste de job crée

    - ajoutJob(listeJob, job) :
        fonction qui ajout le job (deuxieme argument) dans la liste de job (premier argument)

    - ajoutProcJob(Job, pid_t, char) :
        fonction qui ajout le processus (deuxieme argument) dans le table de processus du job (premier argument)
        ~> renvoie 0 si le processus a bien été ajouté, 1 sinon

    - etatToChar(enum etat) : 
        fonction qui renverra une chaine de charactères correspondant à un état
        ~> renvoie la chaîne de charactères correspondante

    - libererJob(job) :
        fonction qui free toute la mémoire allouée par le job

    - viderListe(listeJob) :
        fonction qui libère la mémoire alloué par la liste de job ( utilisant donc la fonction precedente)
    
    - affichageJob(job, int) : 
        fonction qui affiche le job sur un canal d'affichage selon si c'est un appel de fonction (deuxieme argument)

    - miseAJour(listeJob, int) :
        fonction qui parcours la liste de job et met a jour l'état de chaque job, et fera un affichage selon la valeur du deuxième argument

    - miseAJour(listeJob, int) : 
        fonction qui mettra a jour seulement les jobs done et Killed, et fera un affichage selon la valeur du deuxième argument
    
    - supprimerJob(listeJob, job) : 
        fonction qui supprime un job (deuxieme argument) de la liste de job (premier argument)

    - afficheProc(job) : 
        fonction qui affiche toute la table de processus du job (premier argument)

- commande.c : 
    - commande_externe(char, listeJob, struct sigaction) :
        fonction qui exécute la commande (premier argument) et met a jour la liste de job (deuxieme argument), en y retablira la reception des signaux ignorés
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - redirection(char, int, int, char, listeJobs, struct sigaction) :
        fonction qui exécute la redirection (premier argument) et met a jour la liste de job (deuxieme argument), en y retablira la reception des signaux ignorés
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - commande_interne(char, int, char, listeJob, struct sigaction) :
        fonction qui exécute la commande, créant un job si nécessaire
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - pipeExec(char, int, char, listeJob, struct sigaction) :
        fonction qui s'occupe de la gestion des pipes
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - substitution(char, int, char, listeJob, struct sigaction) :
        fonction qui s'occupe de la gestion des substitutions
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - commande_externeSub(char, int, int, char, listeJob, struct sigaction) :
        fonction qui sera appeler par la fonction precedente (meme principe que commande_externe)
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

- fonctions.h :
    - pwd() :
        fonction qui affichera le chemin du répertoire courant
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - exitCommande(char) : 
        fonction qui nous permettera de quitter jsh avec un code de retour
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - cd(char) : 
        fonction qui nous permettera de changer de répertoire
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - afficheJobs(listeJobs, char, char) :
        fonction qui sera appeler quand on voudra faire "jobs", affichera la liste de josb selon les options passe en arguments
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - killC(listeJobs, int, char) :
        fonction qui sera appeler quand on voudra tuer un job ou plus, selon les arguments donnés
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - fg(listeJobs, int) : 
        fonction qui sera appeler quand on voudra relancer un job en avant plan, selon lejob donne en argument
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon

    - bg(listeJobs, int) : 
        fonction qui sera appeler quand on voudra relancer un job en arriere plan, selon lejob donne en argument
        ~> renvoie 0 si la commande a bien été exécutée, 1 sinon


    
    
