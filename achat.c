#include "achat.h"

void initialiser_file_achats(FileAchats *file) {
    file->tete = NULL;
    file->queue = NULL;
}

void enfiler_achat(FileAchats *file, int id_achat, int id_med, int id_fourn,
                   char *nom, int qte, float prix) {
    NoeudAchat *nouveau = (NoeudAchat*)malloc(sizeof(NoeudAchat));
    if (!nouveau) return;

    nouveau->id_achat = id_achat;
    nouveau->id_medicament = id_med;
    nouveau->id_fournisseur = id_fourn;
    strncpy(nouveau->nom_medicament, nom, MAX_NOM - 1);
    nouveau->quantite = qte;
    nouveau->prix_unitaire = prix;
    strcpy(nouveau->statut, "En attente");
    nouveau->date = time(NULL);
    nouveau->suivant = NULL;

    if (file->queue == NULL) {
        file->tete = file->queue = nouveau;
    } else {
        file->queue->suivant = nouveau;
        file->queue = nouveau;
    }
}

NoeudAchat* defiler_achat(FileAchats *file) {
    if (file->tete == NULL) return NULL;

    NoeudAchat *temp = file->tete;
    file->tete = file->tete->suivant;

    if (file->tete == NULL) {
        file->queue = NULL;
    }

    return temp;
}

void afficher_file_achats(FileAchats *file) {
    if (!file->tete) {
        printf("\n     Aucun achat en attente.\n");
        return;
    }

    printf("\n    FILE DES ACHATS (FIFO)\n");
    printf("========================================================================\n");
    printf("|| ID ACH ||       MÉDICAMENT         || QTÉ  || PRIX(DH) ||    STATUT     \n");
    printf("========================================================================\n");

    NoeudAchat *courant = file->tete;
    while (courant) {
        printf("||  %5d || %-25s || %4d || %9.2f || %-12s ||\n",
               courant->id_achat, courant->nom_medicament,
               courant->quantite, courant->prix_unitaire, courant->statut);
        courant = courant->suivant;
    }
    printf("========================================================================\n");
}

int traiter_achat(FileAchats *file, Medicament **medicaments) {
    NoeudAchat *achat = defiler_achat(file);
    if (!achat) {
        printf("\n    Aucun achat à traiter!\n");
        return 0;
    }

    printf("\n    TRAITEMENT ACHAT #%d\n", achat->id_achat);
    printf("   =======================================================================\n");
    printf("   Médicament: %s\n", achat->nom_medicament);
    printf("   Quantité: %d\n", achat->quantite);
    printf("   Prix unitaire: %.2f DH\n", achat->prix_unitaire);

    Medicament *med = rechercher_medicament(*medicaments, achat->id_medicament);
    if (med) {
        med->quantite += achat->quantite;
        printf("\n    Stock mis à jour!\n");
        printf("    Nouveau stock: %d\n", med->quantite);
    } else {
        printf("\n     Médicament non trouvé dans la base!\n");
    }

    free(achat);
    return 1;
}

void liberer_file_achats(FileAchats *file) {
    while (file->tete) {
        NoeudAchat *temp = defiler_achat(file);
        free(temp);
    }
}

int est_file_vide(FileAchats *file) {
    return (file->tete == NULL);
}

int taille_file(FileAchats *file) {
    int count = 0;
    NoeudAchat *courant = file->tete;
    while (courant) {
        count++;
        courant = courant->suivant;
    }
    return count;
}

void sauvegarder_achats(FileAchats *file, const char *fichier) {
    FILE *f = fopen(fichier, "wb");
    if (!f) return;

    NoeudAchat *courant = file->tete;
    while (courant) {
        fwrite(courant, sizeof(NoeudAchat), 1, f);
        courant = courant->suivant;
    }
    fclose(f);
}

FileAchats* charger_achats(const char *fichier) {
    FILE *f = fopen(fichier, "rb");
    if (!f) return NULL;

    FileAchats *file = (FileAchats*)malloc(sizeof(FileAchats));
    initialiser_file_achats(file);

    NoeudAchat temp;
    while (fread(&temp, sizeof(NoeudAchat), 1, f) == 1) {
        enfiler_achat(file, temp.id_achat, temp.id_medicament,
                     temp.id_fournisseur, temp.nom_medicament,
                     temp.quantite, temp.prix_unitaire);
    }
    fclose(f);
    return file;
}
