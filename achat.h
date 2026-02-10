#ifndef ACHAT_H_INCLUDED
#define ACHAT_H_INCLUDED

#ifndef ACHAT_H
#define ACHAT_H

#include "types.h"
#include "medicament.h"

// Prototypes FILE (FIFO)
void initialiser_file_achats(FileAchats *file);
void enfiler_achat(FileAchats *file, int id_achat, int id_med, int id_fourn,
                   char *nom, int qte, float prix);
NoeudAchat* defiler_achat(FileAchats *file);
void afficher_file_achats(FileAchats *file);
int traiter_achat(FileAchats *file, Medicament **medicaments);
void liberer_file_achats(FileAchats *file);
int est_file_vide(FileAchats *file);
int taille_file(FileAchats *file);
void sauvegarder_achats(FileAchats *file, const char *fichier);
FileAchats* charger_achats(const char *fichier);

#endif

#endif // ACHAT_H_INCLUDED
