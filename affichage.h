#ifndef AFFICHAGE_H_INCLUDED
#define AFFICHAGE_H_INCLUDED


#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "types.h"

// Prototypes d'affichage
void afficher_banniere();
void afficher_menu_connexion();
void afficher_menu_admin();
void afficher_menu_vendeur();
void afficher_menu_gestionnaire();
void effacer_ecran();
void pause_ecran();
void afficher_ligne_simple();
void afficher_statistiques(Medicament *medicaments, Vente *ventes,
                           Fournisseur *fournisseurs);

#endif






#endif // AFFICHAGE_H_INCLUDED