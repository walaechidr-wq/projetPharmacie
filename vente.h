#ifndef VENTE_H_INCLUDED
#define VENTE_H_INCLUDED


#ifndef VENTE_H
#define VENTE_H

#include "types.h"
#include "medicament.h"

// Prototypes
Vente* creer_vente(int id_v, int id_m, char *nom, int qte, float montant, int id_vendeur);
void ajouter_vente(Vente **tete, Vente *nouvelle);
void afficher_ventes(Vente *tete);
void afficher_ventes_reverse(Vente *tete);
void afficher_ventes_par_vendeur(Vente *tete, int id_vendeur);
int traiter_vente(Medicament **med_tete, Vente **vente_tete, int id_vendeur);
void liberer_ventes(Vente **tete);
void sauvegarder_ventes(Vente *tete, const char *fichier);
Vente* charger_ventes(const char *fichier);
float chiffre_affaires_total(Vente *tete);
int nombre_ventes(Vente *tete);

#endif

#endif // VENTE_H_INCLUDED
