#ifndef TYPES_H_INCLUDED
#define TYPES_H_INCLUDED

#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOM 50
#define MAX_CATEGORIE 30
#define MAX_USERNAME 30
#define MAX_PASSWORD 50

// ==================== STRUCTURES ====================

// Structure Utilisateur
typedef struct Utilisateur {
    int id;
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char role[20]; // "admin", "vendeur", "gestionnaire"
    int actif;
    struct Utilisateur *suivant;
} Utilisateur;

// Structure Médicament (Liste Chaînée Simple)
typedef struct Medicament {
    int id;
    char nom[MAX_NOM];
    char categorie[MAX_CATEGORIE];
    float prix;
    int quantite;
    int seuil_alerte;
    int id_fournisseur;
    struct Medicament *suivant;
} Medicament;

// Structure Fournisseur (Liste Doublement Chaînée)
typedef struct Fournisseur {
    int id;
    char nom[MAX_NOM];
    char telephone[20];
    char adresse[100];
    struct Fournisseur *precedent;
    struct Fournisseur *suivant;
} Fournisseur;

// Structure Vente
typedef struct Vente {
    int id_vente;
    int id_medicament;
    char nom_medicament[MAX_NOM];
    int quantite;
    float montant;
    int id_vendeur;
    time_t date;
    struct Vente *precedent;
    struct Vente *suivant;
} Vente;

// Structure Achat/Commande (File)
typedef struct NoeudAchat {
    int id_achat;
    int id_medicament;
    int id_fournisseur;
    char nom_medicament[MAX_NOM];
    int quantite;
    float prix_unitaire;
    char statut[20]; // "En attente", "Validé", "Livré"
    time_t date;
    struct NoeudAchat *suivant;
} NoeudAchat;

typedef struct {
    NoeudAchat *tete;
    NoeudAchat *queue;
} FileAchats;

// Structure Alerte Stock (Pile)
typedef struct NoeudAlerte {
    int id_medicament;
    char nom[MAX_NOM];
    int quantite_actuelle;
    int seuil;
    struct NoeudAlerte *suivant;
} NoeudAlerte;

typedef struct {
    NoeudAlerte *sommet;
    int taille;
} PileAlertes;

// Structure Mouvement Stock (Liste Circulaire)
typedef struct NoeudMouvement {
    int id;
    int id_medicament;
    char type[20]; // "Entrée", "Sortie"
    int quantite;
    time_t date;
    struct NoeudMouvement *suivant;
} NoeudMouvement;

typedef struct {
    NoeudMouvement *tete;
    int taille;
} ListeCirculaireMouvements;

#endif

#endif // TYPES_H_INCLUDED
