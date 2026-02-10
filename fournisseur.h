#ifndef FOURNISSEUR_H_INCLUDED
#define FOURNISSEUR_H_INCLUDED


#ifndef FOURNISSEUR_H
#define FOURNISSEUR_H

#include "types.h"

// Prototypes
Fournisseur* creer_fournisseur(int id, char *nom, char *tel, char *adresse);
void ajouter_fournisseur(Fournisseur **tete, Fournisseur *nouveau);
void afficher_fournisseurs(Fournisseur *tete);
void afficher_fournisseurs_reverse(Fournisseur *tete);
Fournisseur* rechercher_fournisseur(Fournisseur *tete, int id);
void modifier_fournisseur(Fournisseur *tete, int id);
void supprimer_fournisseur(Fournisseur **tete, int id);
void liberer_fournisseurs(Fournisseur **tete);
void sauvegarder_fournisseurs(Fournisseur *tete, const char *fichier);
Fournisseur* charger_fournisseurs(const char *fichier);

#endif


#endif // FOURNISSEUR_H_INCLUDED
