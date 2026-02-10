#include "types.h"
#include "utilisateur.h"
#include "medicament.h"
#include "fournisseur.h"
#include "vente.h"
#include "achat.h"
#include "stock.h"
#include "affichage.h"
#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
    #define CLEAR_SCREEN "cls"
    #define PAUSE_SCREEN system("pause")
#else
    #define CLEAR_SCREEN "clear"
    #define PAUSE_SCREEN getchar()
#endif
// Variables globales
Utilisateur *utilisateurs = NULL;
Medicament *medicaments = NULL;
Fournisseur *fournisseurs = NULL;
Vente *ventes = NULL;
FileAchats file_achats;
PileAlertes pile_alertes;
ListeCirculaireMouvements mouvements_stock;

// Fichiers
#define FICHIER_USERS "users.dat"
#define FICHIER_MEDS "medicaments.dat"
#define FICHIER_FOURNS "fournisseurs.dat"
#define FICHIER_VENTES "ventes.dat"
#define FICHIER_ACHATS "achats.dat"

// Prototypes
void menu_admin(Utilisateur *user);
void menu_vendeur(Utilisateur *user);
void menu_gestionnaire(Utilisateur *user);
void initialiser_systeme();
void sauvegarder_tout();
void charger_tout();
void creer_donnees_test();
void attendre_touche();

void attendre_touche() {
    printf("\n   Appuyez sur une touche pour continuer...");
    fflush(stdout);
    #ifdef _WIN32
        _getch();
    #else
        getchar();
    #endif
}

int main() {
    // Configuration console Windows
    #ifdef _WIN32
    SetConsoleOutputCP(65001); // UTF-8
    #endif

    int choix;
    char username[MAX_USERNAME], password[MAX_PASSWORD];
    Utilisateur *user_connecte = NULL;

    initialiser_systeme();

    // Cr�er un admin par d�faut
    if (!utilisateurs) {
        creer_donnees_test();
    }

    while (1) {
        system(CLEAR_SCREEN);
        afficher_banniere();
        afficher_menu_connexion();
        scanf("%d", &choix);

        switch (choix) {
            case 1: // Connexion
                printf("\n   Username: ");
                scanf("%s", username);
                printf("   Password: ");
                scanf("%s", password);

                user_connecte = authentifier(utilisateurs, username, password);

                if (user_connecte) {
                    printf("\n   Connexion reussie! Bienvenue %s (%s)\n",
                           user_connecte->username, user_connecte->role);
                    attendre_touche();

                    if (strcmp(user_connecte->role, "admin") == 0) {
                        menu_admin(user_connecte);
                    } else if (strcmp(user_connecte->role, "vendeur") == 0) {
                        menu_vendeur(user_connecte);
                    } else if (strcmp(user_connecte->role, "gestionnaire") == 0) {
                        menu_gestionnaire(user_connecte);
                    }
                } else {
                    printf("\n   Echec de connexion!\n");
                    attendre_touche();
                }
                break;

            case 2:
                printf("\n     Fonction reservee aux administrateurs.\n");
                attendre_touche();
                break;

            case 0:
                printf("\n    Sauvegarde en cours...\n");
                sauvegarder_tout();
                printf("   Au revoir!\n\n");

                liberer_utilisateurs(&utilisateurs);
                liberer_medicaments(&medicaments);
                liberer_fournisseurs(&fournisseurs);
                liberer_ventes(&ventes);
                liberer_file_achats(&file_achats);
                liberer_pile_alertes(&pile_alertes);
                liberer_liste_circulaire(&mouvements_stock);

                return 0;

            default:
                printf("\n    Choix invalide!\n");
                attendre_touche();
        }
    }

    return 0;
}

void menu_admin(Utilisateur *user) {
    int choix, id;
    char nom[MAX_NOM], cat[MAX_CATEGORIE], tel[20], adresse[100];
    char username[MAX_USERNAME], password[MAX_PASSWORD], role[20];
    float prix;
    int qte, seuil, id_fourn;

    while (1) {
        system(CLEAR_SCREEN);
        afficher_banniere();
        printf("\n   Connecte: %s (Administrateur)\n", user->username);
        afficher_menu_admin();
        scanf("%d", &choix);

        switch (choix) {
            case 1: // Ajouter m�dicament
                printf("\n    AJOUT MEDICAMENT\n");
                printf("   ID: "); scanf("%d", &id);
                printf("   Nom: "); scanf(" %[^\n]", nom);
                printf("   Categorie: "); scanf(" %[^\n]", cat);
                printf("   Prix: "); scanf("%f", &prix);
                printf("   Quantite: "); scanf("%d", &qte);
                printf("   Seuil alerte: "); scanf("%d", &seuil);
                printf("   ID Fournisseur: "); scanf("%d", &id_fourn);

                Medicament *med = creer_medicament(id, nom, cat, prix, qte, seuil, id_fourn);
                ajouter_medicament(&medicaments, med);
                printf("\n    Medicament ajoute!\n");
                attendre_touche();
                break;

            case 2: // Afficher m�dicaments
                afficher_medicaments(medicaments);
                attendre_touche();
                break;

            case 3: // Modifier
                printf("\n   ID du medicament: ");
                scanf("%d", &id);
                modifier_medicament(medicaments, id);
                attendre_touche();
                break;

            case 4: // Supprimer
                printf("\n   ID a supprimer: ");
                scanf("%d", &id);
                supprimer_medicament(&medicaments, id);
                attendre_touche();
                break;

            case 5: // Ajouter fournisseur
                printf("\n    AJOUT FOURNISSEUR\n");
                printf("   ID: "); scanf("%d", &id);
                printf("   Nom: "); scanf(" %[^\n]", nom);
                printf("   Telephone: "); scanf("%s", tel);
                printf("   Adresse: "); scanf(" %[^\n]", adresse);

                Fournisseur *fourn = creer_fournisseur(id, nom, tel, adresse);
                ajouter_fournisseur(&fournisseurs, fourn);
                printf("\n    Fournisseur ajoute!\n");
                attendre_touche();
                break;

            case 6: // Afficher fournisseurs
                afficher_fournisseurs(fournisseurs);
                attendre_touche();
                break;

            case 7: // Modifier fournisseur
                printf("\n   ID du fournisseur: ");
                scanf("%d", &id);
                modifier_fournisseur(fournisseurs, id);
                attendre_touche();
                break;

            case 8: // Tri bulles
                printf("\n    Tri a bulles (O(n�))...\n");
                tri_bulles_medicaments(medicaments);
                afficher_medicaments(medicaments);
                attendre_touche();
                break;

            case 9: // Tri fusion
                printf("\n    Tri fusion \n");
                medicaments = tri_fusion_medicaments(medicaments);
                afficher_medicaments(medicaments);
                attendre_touche();
                break;

            case 10: // Alertes
                generer_alertes_stock(medicaments, &pile_alertes);
                afficher_pile_alertes(&pile_alertes);
                attendre_touche();
                break;

            case 11: // Afficher users
                afficher_utilisateurs(utilisateurs);
                attendre_touche();
                break;

            case 12: // Ajouter user
                printf("\n    NOUVEL UTILISATEUR\n");
                printf("   ID: "); scanf("%d", &id);
                printf("   Username: "); scanf("%s", username);
                printf("   Password: "); scanf("%s", password);
                printf("   Role (admin/vendeur/gestionnaire): "); scanf("%s", role);

                Utilisateur *new_user = creer_utilisateur(id, username, password, role);
                ajouter_utilisateur(&utilisateurs, new_user);
                printf("\n   Utilisateur cree!\n");
                attendre_touche();
                break;

            case 13: // Modifier user
                printf("\n   ID utilisateur: ");
                scanf("%d", &id);
                modifier_utilisateur(utilisateurs, id);
                attendre_touche();
                break;

            case 14: // D�sactiver
                printf("\n   ID a desactiver: ");
                scanf("%d", &id);
                desactiver_utilisateur(utilisateurs, id);
                attendre_touche();
                break;

            case 15: // Stats
                afficher_statistiques(medicaments, ventes, fournisseurs);
                attendre_touche();
                break;

            case 16: // Rapport stock
                generer_alertes_stock(medicaments, &pile_alertes);
                afficher_pile_alertes(&pile_alertes);
                attendre_touche();
                break;

            case 17: // Sauvegarder
                sauvegarder_tout();
                printf("\n    Donnees sauvegardees!\n");
                attendre_touche();
                break;

            case 18: // Charger
                charger_tout();
                printf("\n    Donnees chargees!\n");
                attendre_touche();
                break;

            case 0:
                return;

            default:
                printf("\n    Choix invalide!\n");
                attendre_touche();
        }
    }
}

void menu_vendeur(Utilisateur *user) {
    int choix, id;

    while (1) {
        system(CLEAR_SCREEN);
        afficher_banniere();
        printf("\n   Connecte: %s (Vendeur)\n", user->username);
        afficher_menu_vendeur();
        scanf("%d", &choix);

        switch (choix) {
            case 1: // Vente
                if (traiter_vente(&medicaments, &ventes, user->id)) {
                    static int id_mvt = 1;
                    ajouter_mouvement(&mouvements_stock, id_mvt++, 0, "Sortie", 0);
                }
                attendre_touche();
                break;

            case 2: // Historique
                afficher_ventes(ventes);
                attendre_touche();
                break;

            case 3: // Rechercher
                printf("\n   ID medicament: ");
                scanf("%d", &id);
                Medicament *m = rechercher_medicament(medicaments, id);
                if (m) {
                    printf("\n    Trouve: %s - %.2f DH (Stock: %d)\n",
                           m->nom, m->prix, m->quantite);
                } else {
                    printf("\n     Non trouve!\n");
                }
                attendre_touche();
                break;

            case 4: // Tous
                afficher_medicaments(medicaments);
                attendre_touche();
                break;

            case 5: // Stats
                afficher_ventes_par_vendeur(ventes, user->id);
                attendre_touche();
                break;

            case 0:
                return;

            default:
                printf("\n     Choix invalide!\n");
                attendre_touche();
        }
    }
}

void menu_gestionnaire(Utilisateur *user) {
    int choix, id, qte;
    static int id_achat = 1;
    static int id_mvt = 1;

    while (1) {
        system(CLEAR_SCREEN);
        afficher_banniere();
        printf("\n   Connecte: %s (Gestionnaire)\n", user->username);
        afficher_menu_gestionnaire();
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                afficher_medicaments(medicaments);
                attendre_touche();
                break;

            case 2: // Commande
                printf("\n    NOUVELLE COMMANDE\n");
                printf("   ID medicament: "); scanf("%d", &id);
                Medicament *med = rechercher_medicament(medicaments, id);
                if (med) {
                    printf("   Quantite: "); scanf("%d", &qte);
                    enfiler_achat(&file_achats, id_achat++, id,
                                 med->id_fournisseur, med->nom, qte, med->prix);
                    printf("\n    Commande ajoutee!\n");
                } else {
                    printf("\n     Introuvable!\n");
                }
                attendre_touche();
                break;

            case 3: // Traiter
                if (traiter_achat(&file_achats, &medicaments)) {
                    ajouter_mouvement(&mouvements_stock, id_mvt++, 0, "Entree", 0);
                }
                attendre_touche();
                break;

            case 4:
                afficher_file_achats(&file_achats);
                attendre_touche();
                break;

            case 5:
                generer_alertes_stock(medicaments, &pile_alertes);
                afficher_pile_alertes(&pile_alertes);
                attendre_touche();
                break;

            case 6:
                afficher_mouvements_circulaire(&mouvements_stock, 20);
                attendre_touche();
                break;

            case 7:
                afficher_fournisseurs(fournisseurs);
                attendre_touche();
                break;

            case 8:
                afficher_statistiques(medicaments, ventes, fournisseurs);
                attendre_touche();
                break;

            case 0:
                return;

            default:
                printf("\n     Choix invalide!\n");
                attendre_touche();
        }
    }
}

void initialiser_systeme() {
    initialiser_file_achats(&file_achats);
    initialiser_pile_alertes(&pile_alertes);
    initialiser_liste_circulaire(&mouvements_stock);
}

void sauvegarder_tout() {
    sauvegarder_utilisateurs(utilisateurs, FICHIER_USERS);
    sauvegarder_medicaments(medicaments, FICHIER_MEDS);
    sauvegarder_fournisseurs(fournisseurs, FICHIER_FOURNS);
    sauvegarder_ventes(ventes, FICHIER_VENTES);
    sauvegarder_achats(&file_achats, FICHIER_ACHATS);
}

void charger_tout() {
    utilisateurs = charger_utilisateurs(FICHIER_USERS);
    medicaments = charger_medicaments(FICHIER_MEDS);
    fournisseurs = charger_fournisseurs(FICHIER_FOURNS);
    ventes = charger_ventes(FICHIER_VENTES);
}

void creer_donnees_test() {
    Utilisateur *admin = creer_utilisateur(1, "admin", "admin123", "admin");
    ajouter_utilisateur(&utilisateurs, admin);

    Utilisateur *vendeur = creer_utilisateur(2, "vendeur", "vente123", "vendeur");
    ajouter_utilisateur(&utilisateurs, vendeur);

    Utilisateur *gest = creer_utilisateur(3, "gestionnaire", "stock123", "gestionnaire");
    ajouter_utilisateur(&utilisateurs, gest);

    Fournisseur *f1 = creer_fournisseur(1, "Pharma Plus", "0612345678", "Casablanca");
    ajouter_fournisseur(&fournisseurs, f1);

    Fournisseur *f2 = creer_fournisseur(2, "MediSupply", "0698765432", "Rabat");
    ajouter_fournisseur(&fournisseurs, f2);

    Medicament *m1 = creer_medicament(1, "Paracetamol", "Antalgique", 15.50, 100, 20, 1);
    ajouter_medicament(&medicaments, m1);

    Medicament *m2 = creer_medicament(2, "Ibuprofene", "Anti-inflammatoire", 25.00, 80, 15, 1);
    ajouter_medicament(&medicaments, m2);

    Medicament *m3 = creer_medicament(3, "Aspirine", "Antalgique", 12.00, 5, 10, 2);
    ajouter_medicament(&medicaments, m3);
}