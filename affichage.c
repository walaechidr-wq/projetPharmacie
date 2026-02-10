#include <stdio.h>
#include <stdlib.h>
#include "affichage.h"
#include "medicament.h"
#include "vente.h"

/* ===== COULEURS ===== */
#define RESET   "\033[0m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define RED     "\033[1;31m"
#define WHITE   "\033[1;37m"

/* =============================== */
void afficher_ligne() {
    printf(CYAN"════════════════════════════════════════════════════════════════════════════════\n"RESET);
}

/* =============================== */
void afficher_banniere() {
    printf("\n");
    afficher_ligne();
    printf(BLUE
           " ██████╗ ██╗  ██╗ █████╗ ██████╗ ███╗   ███╗ █████╗  ██████╗ ██╗███████╗\n"
           " ██╔══██╗██║  ██║██╔══██╗██╔══██╗████╗ ████║██╔══██╗██╔════╝ ██║██╔════╝\n"
           " ██████╔╝███████║███████║██████╔╝██╔████╔██║███████║██║  ███╗██║█████╗  \n"
           " ██╔═══╝ ██╔══██║██╔══██║██╔══██╗██║╚██╔╝██║██╔══██║██║   ██║██║██╔══╝  \n"
           " ██║     ██║  ██║██║  ██║██║  ██║██║ ╚═╝ ██║██║  ██║╚██████╔╝██║███████╗\n"
           " ╚═╝     ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝╚═╝  ╚═╝ ╚═════╝ ╚═╝╚══════╝\n"
           RESET);
    printf(GREEN"                   🏥 SYSTÈME DE GESTION DE PHARMACIE 🏥\n"RESET);
    afficher_ligne();
}

/* =============================== */
void afficher_menu_connexion() {
    afficher_ligne();
    printf(YELLOW" 🔐 AUTHENTIFICATION\n"RESET);
    afficher_ligne();

    printf(WHITE"   [1] ➜ Se connecter\n");
    printf("   [2] ➜ Créer un compte (Admin requis)\n");
    printf("   [0] ➜ Quitter\n");

    afficher_ligne();
    printf(GREEN"   ➜ Votre choix : "RESET);
}

/* =============================== */
void afficher_menu_admin() {
    afficher_ligne();
    printf(YELLOW" 👑 MENU ADMINISTRATEUR\n"RESET);
    afficher_ligne();

    printf(CYAN" 📦 MÉDICAMENTS\n"RESET);
    printf("   [1] Ajouter médicament\n");
    printf("   [2] Afficher médicaments\n");
    printf("   [3] Modifier médicament\n");
    printf("   [4] Supprimer médicament\n\n");

    printf(CYAN" 🚚 FOURNISSEURS\n"RESET);
    printf("   [5] Ajouter fournisseur\n");
    printf("   [6] Afficher fournisseurs\n");
    printf("   [7] Modifier fournisseur\n\n");

    printf(CYAN" 👤 UTILISATEURS\n"RESET);
    printf("   [11] Afficher utilisateurs\n");
    printf("   [12] Ajouter utilisateur\n");
    printf("   [13] Modifier utilisateur\n");
    printf("   [14] Désactiver utilisateur\n\n");

    printf(CYAN" 📊 STATISTIQUES & SYSTÈME\n"RESET);
    printf("   [15] Statistiques générales\n");
    printf("   [16] Rapport stock\n");
    printf("   [17] Sauvegarder données\n");
    printf("   [18] Charger données\n");
    printf("   [10] Alertes stock\n");
    printf("   [0]  Déconnexion\n");

    afficher_ligne();
    printf(GREEN"   ➜ Votre choix : "RESET);
}

/* =============================== */
void afficher_menu_vendeur() {
    afficher_ligne();
    printf(YELLOW" 🧾 MENU VENDEUR\n"RESET);
    afficher_ligne();

    printf("   [1] Effectuer une vente\n");
    printf("   [2] Historique des ventes\n");
    printf("   [3] Rechercher un médicament\n");
    printf("   [4] Afficher les médicaments\n");
    printf("   [5] Mes statistiques\n");
    printf("   [6] Déconnexion\n");

    afficher_ligne();
    printf(GREEN"   ➜ Votre choix : "RESET);
}

/* =============================== */
void afficher_menu_gestionnaire() {
    afficher_ligne();
    printf(YELLOW" 📦 MENU GESTIONNAIRE DE STOCK\n"RESET);
    afficher_ligne();

    printf("   [1] Afficher médicaments\n");
    printf("   [2] Passer une commande (File)\n");
    printf("   [3] Traiter commande (FIFO)\n");
    printf("   [4] Afficher file commandes\n");
    printf("   [5] Alertes stock (Pile)\n");
    printf("   [6] Mouvements stock (Circulaire)\n");
    printf("   [7] Afficher fournisseurs\n");
    printf("   [8] Statistiques stock\n");
    printf("   [0] Déconnexion\n");

    afficher_ligne();
    printf(GREEN"   ➜ Votre choix : "RESET);
}

/* =============================== */
void effacer_ecran() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* =============================== */
void pause_ecran() {
    printf(YELLOW"\n   ⏸ Appuyez sur Entrée pour continuer..."RESET);
    getchar();
}

/* =============================== */
void afficher_statistiques(Medicament *medicaments, Vente *ventes, Fournisseur *fournisseurs) {
    int nb_med = compter_medicaments(medicaments);
    int nb_ventes = nombre_ventes(ventes);
    float ca = chiffre_affaires_total(ventes);
    float stock = valeur_totale_stock(medicaments);

    int nb_fourn = 0;
    while (fournisseurs) {
        nb_fourn++;
        fournisseurs = fournisseurs->suivant;
    }

    afficher_ligne();
    printf(YELLOW" 📊 STATISTIQUES GÉNÉRALES\n"RESET);
    afficher_ligne();

    printf("   💊 Médicaments : %d\n", nb_med);
    printf("   📦 Valeur stock : %.2f DH\n", stock);
    printf("   🚚 Fournisseurs : %d\n", nb_fourn);
    printf("   🧾 Ventes : %d\n", nb_ventes);
    printf("   💰 Chiffre d'affaires : %.2f DH\n", ca);

    afficher_ligne();
}
