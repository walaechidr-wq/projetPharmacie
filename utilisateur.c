#include "utilisateur.h"

char* hasher_password(char *password) {
    // Simple hashage (dans un vrai système, utiliser bcrypt ou similaire)
    static char hashed[MAX_PASSWORD];
    int i;
    for (i = 0; password[i] != '\0'; i++) {
        hashed[i] = password[i] ^ 0x5A; // XOR simple
    }
    hashed[i] = '\0';
    return hashed;
}

Utilisateur* creer_utilisateur(int id, char *username, char *password, char *role) {
    Utilisateur *nouveau = (Utilisateur*)malloc(sizeof(Utilisateur));
    if (!nouveau) return NULL;

    nouveau->id = id;
    strncpy(nouveau->username, username, MAX_USERNAME - 1);
    strncpy(nouveau->password, hasher_password(password), MAX_PASSWORD - 1);
    strncpy(nouveau->role, role, 19);
    nouveau->actif = 1;
    nouveau->suivant = NULL;
    return nouveau;
}

void ajouter_utilisateur(Utilisateur **tete, Utilisateur *nouveau) {
    if (!nouveau) return;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Utilisateur *temp = *tete;
        while (temp->suivant) {
            temp = temp->suivant;
        }
        temp->suivant = nouveau;
    }
}

Utilisateur* authentifier(Utilisateur *tete, char *username, char *password) {
    char *hashed = hasher_password(password);
    Utilisateur *courant = tete;

    while (courant) {
        if (strcmp(courant->username, username) == 0 &&
            strcmp(courant->password, hashed) == 0 &&
            courant->actif) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

void afficher_utilisateurs(Utilisateur *tete) {
    if (!tete) {
        printf("\n     Aucun utilisateur.\n");
        return;
    }

    printf("\n================================================================\n");
    printf("||  ID  ||       USERNAME           ||      RÔLE        ||   STATUT || \n");
    printf("==================================================================\n");

    Utilisateur *courant = tete;
    while (courant) {
        printf("|| %4d || %-24s || %-16s || %-9s ||\n",
               courant->id, courant->username, courant->role,
               courant->actif ? "Actif" : "Inactif");
        courant = courant->suivant;
    }
    printf("===================================================================\n");
}

void modifier_utilisateur(Utilisateur *tete, int id) {
    Utilisateur *courant = tete;
    while (courant && courant->id != id) {
        courant = courant->suivant;
    }

    if (courant) {
        char nouveau_role[20];
        printf("   Nouveau rôle (admin/vendeur/gestionnaire): ");
        scanf("%s", nouveau_role);
        strncpy(courant->role, nouveau_role, 19);
        printf("\n    Utilisateur modifié!\n");
    } else {
        printf("\n    Utilisateur non trouvé!\n");
    }
}

void desactiver_utilisateur(Utilisateur *tete, int id) {
    Utilisateur *courant = tete;
    while (courant && courant->id != id) {
        courant = courant->suivant;
    }

    if (courant) {
        courant->actif = 0;
        printf("\n    Utilisateur désactivé!\n");
    } else {
        printf("\n    Utilisateur non trouvé!\n");
    }
}

void liberer_utilisateurs(Utilisateur **tete) {
    Utilisateur *courant = *tete, *suivant;
    while (courant) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    *tete = NULL;
}

void sauvegarder_utilisateurs(Utilisateur *tete, const char *fichier) {
    FILE *f = fopen(fichier, "wb");
    if (!f) return;

    Utilisateur *courant = tete;
    while (courant) {
        fwrite(courant, sizeof(Utilisateur), 1, f);
        courant = courant->suivant;
    }
    fclose(f);
}

Utilisateur* charger_utilisateurs(const char *fichier) {
    FILE *f = fopen(fichier, "rb");
    if (!f) return NULL;

    Utilisateur *tete = NULL;
    Utilisateur temp;

    while (fread(&temp, sizeof(Utilisateur), 1, f) == 1) {
        Utilisateur *nouveau = creer_utilisateur(temp.id, temp.username, "", temp.role);
        strcpy(nouveau->password, temp.password); // Déjà hashé
        nouveau->actif = temp.actif;
        ajouter_utilisateur(&tete, nouveau);
    }
    fclose(f);
    return tete;
}
