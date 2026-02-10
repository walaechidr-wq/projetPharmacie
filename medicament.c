#include "medicament.h"

Medicament* creer_medicament(int id, char *nom, char *cat, float prix, int qte, int seuil, int id_fourn) {
    Medicament *nouveau = (Medicament*)malloc(sizeof(Medicament));
    if (!nouveau) return NULL;

    nouveau->id = id;
    strncpy(nouveau->nom, nom, MAX_NOM - 1);
    strncpy(nouveau->categorie, cat, MAX_CATEGORIE - 1);
    nouveau->prix = prix;
    nouveau->quantite = qte;
    nouveau->seuil_alerte = seuil;
    nouveau->id_fournisseur = id_fourn;
    nouveau->suivant = NULL;
    return nouveau;
}

void ajouter_medicament(Medicament **tete, Medicament *nouveau) {
    if (!nouveau) return;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Medicament *temp = *tete;
        while (temp->suivant) {
            temp = temp->suivant;
        }
        temp->suivant = nouveau;
    }
}

void afficher_medicaments(Medicament *tete) {
    if (!tete) {
        printf("\n     Aucun médicament.\n");
        return;
    }

    printf("\n===================================================================================\n");
    printf("  ID ||         NOM              ||    CATÉGORIE     ||  PRIX(DH) || STOCK  || SEUIL  ||\n");
    printf("=====================================================================================\n");

    Medicament *courant = tete;
    while (courant) {
        char alerte = (courant->quantite <= courant->seuil_alerte) ? '!' : ' ';
        printf("|| %4d || %-25s || %-16s |- %9.2f ||%5d%c || %6d ||\n",
               courant->id, courant->nom, courant->categorie,
               courant->prix, courant->quantite, alerte, courant->seuil_alerte);
        courant = courant->suivant;
    }
    printf("=======================================================================================\n");
}

Medicament* rechercher_medicament(Medicament *tete, int id) {
    Medicament *courant = tete;
    while (courant) {
        if (courant->id == id) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

Medicament* rechercher_par_nom(Medicament *tete, char *nom) {
    Medicament *courant = tete;
    while (courant) {
        if (strcmp(courant->nom, nom) == 0) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

void modifier_medicament(Medicament *tete, int id) {
    Medicament *med = rechercher_medicament(tete, id);
    if (!med) {
        printf("\n    Médicament non trouvé!\n");
        return;
    }

    printf("\n   Modification du médicament: %s\n", med->nom);
    printf("   Nouveau prix (actuel: %.2f): ", med->prix);
    scanf("%f", &med->prix);
    printf("   Nouveau seuil d'alerte (actuel: %d): ", med->seuil_alerte);
    scanf("%d", &med->seuil_alerte);
    printf("\n    Médicament modifié!\n");
}

void supprimer_medicament(Medicament **tete, int id) {
    if (!*tete) return;

    Medicament *courant = *tete, *precedent = NULL;

    if (courant->id == id) {
        *tete = courant->suivant;
        free(courant);
        printf("\n    Médicament supprimé!\n");
        return;
    }

    while (courant && courant->id != id) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant) {
        precedent->suivant = courant->suivant;
        free(courant);
        printf("\n   Médicament supprimé!\n");
    } else {
        printf("\n   Médicament non trouvé!\n");
    }
}

void liberer_medicaments(Medicament **tete) {
    Medicament *courant = *tete, *suivant;
    while (courant) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    *tete = NULL;
}

// TRI À BULLES - O(n²)
void tri_bulles_medicaments(Medicament *tete) {
    if (!tete) return;

    int echange;
    Medicament *ptr1, *lptr = NULL;

    do {
        echange = 0;
        ptr1 = tete;

        while (ptr1->suivant != lptr) {
            if (ptr1->prix > ptr1->suivant->prix) {
                // Échanger les données
                int t_id = ptr1->id;
                char t_nom[MAX_NOM], t_cat[MAX_CATEGORIE];
                float t_prix = ptr1->prix;
                int t_qte = ptr1->quantite, t_seuil = ptr1->seuil_alerte;
                int t_fourn = ptr1->id_fournisseur;

                ptr1->id = ptr1->suivant->id;
                strcpy(t_nom, ptr1->nom);
                strcpy(ptr1->nom, ptr1->suivant->nom);
                strcpy(ptr1->suivant->nom, t_nom);

                strcpy(t_cat, ptr1->categorie);
                strcpy(ptr1->categorie, ptr1->suivant->categorie);
                strcpy(ptr1->suivant->categorie, t_cat);

                ptr1->prix = ptr1->suivant->prix;
                ptr1->suivant->prix = t_prix;

                ptr1->quantite = ptr1->suivant->quantite;
                ptr1->suivant->quantite = t_qte;

                ptr1->seuil_alerte = ptr1->suivant->seuil_alerte;
                ptr1->suivant->seuil_alerte = t_seuil;

                ptr1->id_fournisseur = ptr1->suivant->id_fournisseur;
                ptr1->suivant->id_fournisseur = t_fourn;

                ptr1->suivant->id = t_id;
                echange = 1;
            }
            ptr1 = ptr1->suivant;
        }
        lptr = ptr1;
    } while (echange);
}

// TRI FUSION - O(n log n)
void scinder(Medicament *source, Medicament **avant, Medicament **apres) {
    Medicament *lent = source, *rapide = source->suivant;
    while (rapide) {
        rapide = rapide->suivant;
        if (rapide) {
            lent = lent->suivant;
            rapide = rapide->suivant;
        }
    }
    *avant = source;
    *apres = lent->suivant;
    lent->suivant = NULL;
}

Medicament* fusion(Medicament *a, Medicament *b) {
    if (!a) return b;
    if (!b) return a;

    Medicament *resultat = NULL;
    if (a->prix <= b->prix) {
        resultat = a;
        resultat->suivant = fusion(a->suivant, b);
    } else {
        resultat = b;
        resultat->suivant = fusion(a, b->suivant);
    }
    return resultat;
}

Medicament* tri_fusion_medicaments(Medicament *tete) {
    if (!tete || !tete->suivant) return tete;

    Medicament *avant, *apres;
    scinder(tete, &avant, &apres);

    avant = tri_fusion_medicaments(avant);
    apres = tri_fusion_medicaments(apres);

    return fusion(avant, apres);
}

void sauvegarder_medicaments(Medicament *tete, const char *fichier) {
    FILE *f = fopen(fichier, "wb");
    if (!f) return;

    Medicament *courant = tete;
    while (courant) {
        fwrite(courant, sizeof(Medicament), 1, f);
        courant = courant->suivant;
    }
    fclose(f);
}

Medicament* charger_medicaments(const char *fichier) {
    FILE *f = fopen(fichier, "rb");
    if (!f) return NULL;

    Medicament *tete = NULL;
    Medicament temp;

    while (fread(&temp, sizeof(Medicament), 1, f) == 1) {
        Medicament *nouveau = creer_medicament(temp.id, temp.nom, temp.categorie,
                                               temp.prix, temp.quantite,
                                               temp.seuil_alerte, temp.id_fournisseur);
        ajouter_medicament(&tete, nouveau);
    }
    fclose(f);
    return tete;
}

int compter_medicaments(Medicament *tete) {
    int count = 0;
    Medicament *courant = tete;
    while (courant) {
        count++;
        courant = courant->suivant;
    }
    return count;
}

float valeur_totale_stock(Medicament *tete) {
    float total = 0;
    Medicament *courant = tete;
    while (courant) {
        total += courant->prix * courant->quantite;
        courant = courant->suivant;
    }
    return total;
}
