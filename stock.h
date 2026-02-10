#ifndef STOCK_H_INCLUDED
#define STOCK_H_INCLUDED

#ifndef STOCK_H
#define STOCK_H

#include "types.h"
#include "medicament.h"

// Prototypes PILE (Alertes Stock)
void initialiser_pile_alertes(PileAlertes *pile);
void empiler_alerte(PileAlertes *pile, int id, char *nom, int qte, int seuil);
NoeudAlerte* depiler_alerte(PileAlertes *pile);
void afficher_pile_alertes(PileAlertes *pile);
void generer_alertes_stock(Medicament *tete, PileAlertes *pile);
void liberer_pile_alertes(PileAlertes *pile);
int est_pile_vide(PileAlertes *pile);

// Prototypes LISTE CIRCULAIRE (Mouvements Stock)
void initialiser_liste_circulaire(ListeCirculaireMouvements *liste);
void ajouter_mouvement(ListeCirculaireMouvements *liste, int id, int id_med,
                       char *type, int qte);
void afficher_mouvements_circulaire(ListeCirculaireMouvements *liste, int nb_tours);
void liberer_liste_circulaire(ListeCirculaireMouvements *liste);

#endif

#endif // STOCK_H_INCLUDED
