#ifndef MEDICAMENT_H
#define MEDICAMENT_H

#include "types.h"

// Prototypes
Medicament* creer_medicament(int id, char *nom, char *cat, float prix, int qte, int seuil, int id_fourn);
void ajouter_medicament(Medicament **tete, Medicament *nouveau);
void afficher_medicaments(Medicament *tete);
Medicament* rechercher_medicament(Medicament *tete, int id);
Medicament* rechercher_par_nom(Medicament *tete, char *nom);
void modifier_medicament(Medicament *tete, int id);
void supprimer_medicament(Medicament **tete, int id);
void liberer_medicaments(Medicament **tete);

// Tri
void tri_bulles_medicaments(Medicament *tete);
Medicament* tri_fusion_medicaments(Medicament *tete);
Medicament* fusion(Medicament *a, Medicament *b);
void scinder(Medicament *source, Medicament **avant, Medicament **apres);

// Fichiers
void sauvegarder_medicaments(Medicament *tete, const char *fichier);
Medicament* charger_medicaments(const char *fichier);

// Statistiques
int compter_medicaments(Medicament *tete);
float valeur_totale_stock(Medicament *tete);

#endif

