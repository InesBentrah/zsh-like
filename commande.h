#ifndef COMMANDE_H
#define COMMANDE_H


int pwd();
int exitCommande(char* a);
int cd(char* ref);
void commande_externe(char *cmd, char **args);

#endif