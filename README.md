# 💊 Système de Gestion de Pharmacie

## 📋 Description
Application complète de gestion de pharmacie en C avec architecture modulaire utilisant toutes les structures de données classiques.

## 🏗️ Architecture du Projet

```
pharmacie/
│
├── types.h              # Structures communes
├── utilisateur.h/.c     # Gestion utilisateurs (Liste Simple)
├── medicament.h/.c      # Gestion médicaments (Liste Simple + Tri)
├── fournisseur.h/.c     # Gestion fournisseurs (Liste Doublement Chaînée)
├── vente.h/.c           # Gestion ventes (Liste Doublement Chaînée)
├── achat.h/.c           # Gestion achats (File FIFO)
├── stock.h/.c           # Alertes stock (Pile LIFO + Liste Circulaire)
├── affichage.h/.c       # Interface utilisateur
├── main.c               # Programme principal
``



## 🔐 Système de Sécurité

### Authentification
- Hashage simple des mots de passe (XOR)
- 3 rôles: **Admin**, **Vendeur**, **Gestionnaire**
- Gestion des permissions par rôle

### Comptes par Défaut
```
Admin:        admin / admin123
Vendeur:      vendeur / vente123
Gestionnaire: gestionnaire / stock123
```

## 📚 Fonctionnalités par Rôle

### 👑 Administrateur
- ✅ Gestion complète des médicaments (CRUD)
- ✅ Gestion des fournisseurs
- ✅ Gestion des utilisateurs
- ✅ Tris et analyses (Bulles, Fusion)
- ✅ Statistiques globales
- ✅ Sauvegarde/Chargement données

### 💰 Vendeur
- ✅ Effectuer des ventes
- ✅ Consulter historique des ventes
- ✅ Rechercher médicaments
- ✅ Voir ses statistiques personnelles

### 📦 Gestionnaire Stock
- ✅ Consulter stocks
- ✅ Passer commandes fournisseurs
- ✅ Traiter commandes
- ✅ Voir alertes stock
- ✅ Historique mouvements
- ✅ Statistiques

## 💾 Persistence des Données

Les données sont sauvegardées dans des fichiers binaires:
- `users.dat` - Utilisateurs
- `medicaments.dat` - Médicaments
- `fournisseurs.dat` - Fournisseurs
- `ventes.dat` - Historique ventes
- `achats.dat` - File des achats





## 📄 Licence

Projet éducatif libre d'utilisation.

## 👨‍💻 Auteur

Développé pour l'apprentissage des structures de données en C.

---

**🚀 Bon apprentissage avec ce système de gestion de pharmacie!**
