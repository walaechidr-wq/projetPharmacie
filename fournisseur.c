#include "fournisseur.h"

Fournisseur* creer_fournisseur(int id, char *nom, char *tel, char *adresse) {
    Fournisseur *nouveau = (Fournisseur*)malloc(sizeof(Fournisseur));
    if (!nouveau) return NULL;

    nouveau->id = id;
    strncpy(nouveau->nom, nom, MAX_NOM - 1);
    strncpy(nouveau->telephone, tel, 19);
    strncpy(nouveau->adresse, adresse, 99);
    nouveau->precedent = NULL;
    nouveau->suivant = NULL;
    return nouveau;
}

void ajouter_fournisseur(Fournisseur **tete, Fournisseur *nouveau) {
    if (!nouveau) return;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Fournisseur *temp = *tete;
        while (temp->suivant) {
            temp = temp->suivant;
        }
        temp->suivant = nouveau;
        nouveau->precedent = temp;
    }
}

void afficher_fournisseurs(Fournisseur *tete) {
    if (!tete) {
        printf("\n     Aucun fournisseur.\n");
        return;
    }

    printf("\n===================================================================================\n");
    printf("  ID  ||          NOM             ||    TÉLÉPHONE     ||          ADRESSE             \n");
    printf("=====================================================================================\n");

    Fournisseur *courant = tete;
    while (courant) {
        printf("|| %4d ||%-24s || %-16s || %-28s ||\n",
               courant->id, courant->nom, courant->telephone, courant->adresse);
        courant = courant->suivant;
    }
    printf("=======================================================================================\n");
}

void afficher_fournisseurs_reverse(Fournisseur *tete) {
    if (!tete) return;

    Fournisseur *dernier = tete;
    while (dernier->suivant) {
        dernier = dernier->suivant;
    }

    printf("\n    FOURNISSEURS (Ordre inverse)\n");
    printf("======================================================\n");
    printf("||  ID  ||          NOM             ||    TÉLÉPHONE      \n");
    printf("======================================================\n");

    while (dernier) {
        printf("|| %4d || %-24s || %-16s ||\n",
               dernier->id, dernier->nom, dernier->telephone);
        dernier = dernier->precedent;
    }
    printf("=========================================================\n");
}

Fournisseur* rechercher_fournisseur(Fournisseur *tete, int id) {
    Fournisseur *courant = tete;
    while (courant) {
        if (courant->id == id) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

void modifier_fournisseur(Fournisseur *tete, int id) {
    Fournisseur *fourn = rechercher_fournisseur(tete, id);
    if (!fourn) {
        printf("\n     Fournisseur non trouvé!\n");
        return;
    }

    printf("\n   Modification de: %s\n", fourn->nom);
    printf("   Nouveau téléphone: ");
    scanf(" %[^\n]", fourn->telephone);
    printf("   Nouvelle adresse: ");
    scanf(" %[^\n]", fourn->adresse);
    printf("\n   ✓ Fournisseur modifié!\n");
}

void supprimer_fournisseur(Fournisseur **tete, int id) {
    if (!*tete) return;

    Fournisseur *courant = *tete;

    while (courant && courant->id != id) {
        courant = courant->suivant;
    }

    if (!courant) {
        printf("\n     Fournisseur non trouvé!\n");
        return;
    }

    if (courant->precedent) {
        courant->precedent->suivant = courant->suivant;
    } else {
        *tete = courant->suivant;
    }

    if (courant->suivant) {
        courant->suivant->precedent = courant->precedent;
    }

    free(courant);
    printf("\n    Fournisseur supprimé!\n");
}

void liberer_fournisseurs(Fournisseur **tete) {
    Fournisseur *courant = *tete, *suivant;
    while (courant) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    *tete = NULL;
}

void sauvegarder_fournisseurs(Fournisseur *tete, const char *fichier) {
    FILE *f = fopen(fichier, "wb");
    if (!f) return;

    Fournisseur *courant = tete;
    while (courant) {
        fwrite(courant, sizeof(Fournisseur), 1, f);
        courant = courant->suivant;
    }
    fclose(f);
}

Fournisseur* charger_fournisseurs(const char *fichier) {
    FILE *f = fopen(fichier, "rb");
    if (!f) return NULL;

    Fournisseur *tete = NULL;
    Fournisseur temp;

    while (fread(&temp, sizeof(Fournisseur), 1, f) == 1) {
        Fournisseur *nouveau = creer_fournisseur(temp.id, temp.nom,
                                                  temp.telephone, temp.adresse);
        ajouter_fournisseur(&tete, nouveau);
    }
    fclose(f);
    return tete;
}
