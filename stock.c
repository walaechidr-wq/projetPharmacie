#include "stock.h"

// ==================== PILE (ALERTES) ====================

void initialiser_pile_alertes(PileAlertes *pile) {
    pile->sommet = NULL;
    pile->taille = 0;
}

void empiler_alerte(PileAlertes *pile, int id, char *nom, int qte, int seuil) {
    NoeudAlerte *nouveau = (NoeudAlerte*)malloc(sizeof(NoeudAlerte));
    if (!nouveau) return;

    nouveau->id_medicament = id;
    strncpy(nouveau->nom, nom, MAX_NOM - 1);
    nouveau->quantite_actuelle = qte;
    nouveau->seuil = seuil;
    nouveau->suivant = pile->sommet;
    pile->sommet = nouveau;
    pile->taille++;
}

NoeudAlerte* depiler_alerte(PileAlertes *pile) {
    if (!pile->sommet) return NULL;

    NoeudAlerte *temp = pile->sommet;
    pile->sommet = pile->sommet->suivant;
    pile->taille--;
    return temp;
}

void afficher_pile_alertes(PileAlertes *pile) {
    if (!pile->sommet) {
        printf("\n    Aucune alerte stock!\n");
        return;
    }

    printf("\n     PILE DES ALERTES STOCK (LIFO)\n");
    printf("   Nombre d'alertes: %d\n", pile->taille);
    printf("======================================================================n");
    printf("||  ID  ||       MÉDICAMENT          || STOCK  || SEUIL  ||    URGENCE    \n");
    printf("======================================================================\n");

    NoeudAlerte *courant = pile->sommet;
    while (courant) {
        char *urgence = (courant->quantite_actuelle == 0) ? "CRITIQUE" :
                       (courant->quantite_actuelle < courant->seuil / 2) ? "HAUTE" : "MOYENNE";
        printf("|| %4d || %-25s || %6d || %6d || %-12s ||\n",
               courant->id_medicament, courant->nom,
               courant->quantite_actuelle, courant->seuil, urgence);
        courant = courant->suivant;
    }
    printf("========================================================================\n");
}

void generer_alertes_stock(Medicament *tete, PileAlertes *pile) {
    liberer_pile_alertes(pile);
    initialiser_pile_alertes(pile);

    Medicament *courant = tete;
    while (courant) {
        if (courant->quantite <= courant->seuil_alerte) {
            empiler_alerte(pile, courant->id, courant->nom,
                          courant->quantite, courant->seuil_alerte);
        }
        courant = courant->suivant;
    }
}

void liberer_pile_alertes(PileAlertes *pile) {
    while (pile->sommet) {
        NoeudAlerte *temp = depiler_alerte(pile);
        free(temp);
    }
}

int est_pile_vide(PileAlertes *pile) {
    return (pile->sommet == NULL);
}

// ==================== LISTE CIRCULAIRE (MOUVEMENTS) ====================

void initialiser_liste_circulaire(ListeCirculaireMouvements *liste) {
    liste->tete = NULL;
    liste->taille = 0;
}

void ajouter_mouvement(ListeCirculaireMouvements *liste, int id, int id_med,
                       char *type, int qte) {
    NoeudMouvement *nouveau = (NoeudMouvement*)malloc(sizeof(NoeudMouvement));
    if (!nouveau) return;

    nouveau->id = id;
    nouveau->id_medicament = id_med;
    strncpy(nouveau->type, type, 19);
    nouveau->quantite = qte;
    nouveau->date = time(NULL);
    nouveau->suivant = nouveau; // Circulaire

    if (liste->tete == NULL) {
        liste->tete = nouveau;
    } else {
        NoeudMouvement *temp = liste->tete;
        while (temp->suivant != liste->tete) {
            temp = temp->suivant;
        }
        temp->suivant = nouveau;
        nouveau->suivant = liste->tete;
    }
    liste->taille++;
}

void afficher_mouvements_circulaire(ListeCirculaireMouvements *liste, int nb_tours) {
    if (!liste->tete) {
        printf("\n     Aucun mouvement.\n");
        return;
    }

    printf("\n    MOUVEMENTS STOCK (Liste Circulaire)\n");
    printf("   Tours: %d | Taille: %d\n", nb_tours, liste->taille);
    printf("===================================================================\n");
    printf("||  ID  || ID MED  ||     TYPE        || QTÉ  ||        DATE          \n");
    printf("===================================================================\n");

    NoeudMouvement *courant = liste->tete;
    int compteur = 0;
    int max_affichage = (nb_tours > 0) ? nb_tours : liste->taille;

    do {
        char date_str[20];
        strftime(date_str, 20, "%Y-%m-%d %H:%M", localtime(&courant->date));

        char symbole = strcmp(courant->type, "Entrée") == 0 ? '+' : '-';
        printf("|| %4d ||  %5d  || %c %-13s || %4d || %19s ||\n",
               courant->id, courant->id_medicament, symbole, courant->type,
               courant->quantite, date_str);

        courant = courant->suivant;
        compteur++;
    } while (courant != liste->tete && compteur < max_affichage);

    printf("======================================================================\n");
}

void liberer_liste_circulaire(ListeCirculaireMouvements *liste) {
    if (!liste->tete) return;

    NoeudMouvement *courant = liste->tete, *suivant;
    do {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    } while (courant != liste->tete);

    liste->tete = NULL;
    liste->taille = 0;
}
