#include "vente.h"

Vente* creer_vente(int id_v, int id_m, char *nom, int qte, float montant, int id_vendeur) {
    Vente *nouvelle = (Vente*)malloc(sizeof(Vente));
    if (!nouvelle) return NULL;

    nouvelle->id_vente = id_v;
    nouvelle->id_medicament = id_m;
    strncpy(nouvelle->nom_medicament, nom, MAX_NOM - 1);
    nouvelle->quantite = qte;
    nouvelle->montant = montant;
    nouvelle->id_vendeur = id_vendeur;
    nouvelle->date = time(NULL);
    nouvelle->precedent = NULL;
    nouvelle->suivant = NULL;
    return nouvelle;
}

void ajouter_vente(Vente **tete, Vente *nouvelle) {
    if (!nouvelle) return;

    if (*tete == NULL) {
        *tete = nouvelle;
    } else {
        Vente *temp = *tete;
        while (temp->suivant) {
            temp = temp->suivant;
        }
        temp->suivant = nouvelle;
        nouvelle->precedent = temp;
    }
}

void afficher_ventes(Vente *tete) {
    if (!tete) {
        printf("\n     Aucune vente.\n");
        return;
    }

    printf("\n==============================================================================\n");
    printf(" ID VTE ||       MÉDICAMENT          || QTÉ  || MONTANT(DH) ||        DATE          \n");
    printf("================================================================================\n");

    Vente *courant = tete;
    while (courant) {
        char date_str[20];
        strftime(date_str, 20, "%Y-%m-%d %H:%M", localtime(&courant->date));
        printf("|| %5d  %-25s || %4d || %10.2f || %19s ||\n",
               courant->id_vente, courant->nom_medicament,
               courant->quantite, courant->montant, date_str);
        courant = courant->suivant;
    }
    printf("==================================================================================\n");
}

void afficher_ventes_reverse(Vente *tete) {
    if (!tete) return;

    Vente *dernier = tete;
    while (dernier->suivant) {
        dernier = dernier->suivant;
    }

    printf("\n    VENTES (Du plus récent au plus ancien)\n");
    printf("==========================================================\n");
    printf(" ID VTE ||      MÉDICAMENT          ||QTÉ  || MONTANT(DH)\n");
    printf("==========================================================\n");

    while (dernier) {
        printf("||  %5d || %-25s || %4d || %10.2f ||\n",
               dernier->id_vente, dernier->nom_medicament,
               dernier->quantite, dernier->montant);
        dernier = dernier->precedent;
    }
    printf("==========================================================\n");
}

void afficher_ventes_par_vendeur(Vente *tete, int id_vendeur) {
    if (!tete) return;

    printf("\n    VENTES DU VENDEUR #%d\n", id_vendeur);
    printf("==========================================================\n");
    printf("|| ID VTE ||       MÉDICAMENT          || QTÉ  || MONTANT(DH)\n");
    printf("==========================================================\n");

    int count = 0;
    float total = 0;
    Vente *courant = tete;

    while (courant) {
        if (courant->id_vendeur == id_vendeur) {
            printf("||  %5d || %-25s || %4d || %10.2f ||\n",
                   courant->id_vente, courant->nom_medicament,
                   courant->quantite, courant->montant);
            count++;
            total += courant->montant;
        }
        courant = courant->suivant;
    }

    printf("===========================================================\n");
    printf("|| TOTAL: %d vente(s)                         || %10.2f ||\n", count, total);
    printf("===========================================================\n");
}

int traiter_vente(Medicament **med_tete, Vente **vente_tete, int id_vendeur) {
    int id_med, quantite;
    static int id_vente = 1;

    printf("\n    NOUVELLE VENTE\n");
    printf(" ======================\n");

    printf("   ID médicament: ");
    scanf("%d", &id_med);

    Medicament *med = rechercher_medicament(*med_tete, id_med);
    if (!med) {
        printf("\n    Médicament introuvable!\n");
        return 0;
    }

    printf("   Nom: %s\n", med->nom);
    printf("   Prix unitaire: %.2f DH\n", med->prix);
    printf("   Stock disponible: %d\n", med->quantite);
    printf("   Quantité à vendre: ");
    scanf("%d", &quantite);

    if (quantite <= 0) {
        printf("\n     Quantité invalide!\n");
        return 0;
    }

    if (quantite > med->quantite) {
        printf("\n     Stock insuffisant!\n");
        return 0;
    }

    float montant = quantite * med->prix;
    med->quantite -= quantite;

    Vente *nouvelle = creer_vente(id_vente++, med->id, med->nom, quantite, montant, id_vendeur);
    ajouter_vente(vente_tete, nouvelle);

    printf("\n    VENTE EFFECTUÉE!\n");
    printf("  =======================\n");
    printf("    Montant: %.2f DH\n", montant);
    printf("    Stock restant: %d\n", med->quantite);

    if (med->quantite <= med->seuil_alerte) {
        printf("     ALERTE: Stock critique!\n");
    }

    return 1;
}

void liberer_ventes(Vente **tete) {
    Vente *courant = *tete, *suivant;
    while (courant) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    *tete = NULL;
}

void sauvegarder_ventes(Vente *tete, const char *fichier) {
    FILE *f = fopen(fichier, "wb");
    if (!f) return;

    Vente *courant = tete;
    while (courant) {
        fwrite(courant, sizeof(Vente), 1, f);
        courant = courant->suivant;
    }
    fclose(f);
}

Vente* charger_ventes(const char *fichier) {
    FILE *f = fopen(fichier, "rb");
    if (!f) return NULL;

    Vente *tete = NULL;
    Vente temp;

    while (fread(&temp, sizeof(Vente), 1, f) == 1) {
        Vente *nouvelle = creer_vente(temp.id_vente, temp.id_medicament,
                                      temp.nom_medicament, temp.quantite,
                                      temp.montant, temp.id_vendeur);
        nouvelle->date = temp.date;
        ajouter_vente(&tete, nouvelle);
    }
    fclose(f);
    return tete;
}

float chiffre_affaires_total(Vente *tete) {
    float total = 0;
    Vente *courant = tete;
    while (courant) {
        total += courant->montant;
        courant = courant->suivant;
    }
    return total;
}

int nombre_ventes(Vente *tete) {
    int count = 0;
    Vente *courant = tete;
    while (courant) {
        count++;
        courant = courant->suivant;
    }
    return count;
}
