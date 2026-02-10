#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include "types.h"

// Prototypes
Utilisateur* creer_utilisateur(int id, char *username, char *password, char *role);
void ajouter_utilisateur(Utilisateur **tete, Utilisateur *nouveau);
Utilisateur* authentifier(Utilisateur *tete, char *username, char *password);
void afficher_utilisateurs(Utilisateur *tete);
void modifier_utilisateur(Utilisateur *tete, int id);
void desactiver_utilisateur(Utilisateur *tete, int id);
void liberer_utilisateurs(Utilisateur **tete);
void sauvegarder_utilisateurs(Utilisateur *tete, const char *fichier);
Utilisateur* charger_utilisateurs(const char *fichier);
char* hasher_password(char *password); // Simple hashage

#endif
