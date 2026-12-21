# 📘 DOCUMENT 1 — `01-GUIDE-UTILISATION.md`

# NetRescue Analyser — Guide d'utilisation

> **Version :** 1.0  
> **Langage :** C  
> **Durée de lecture estimée :** 10 à 15 minutes  
> **Prérequis :** Aucune connaissance du code source n'est nécessaire.

---

## Sommaire

1. Introduction
2. Principe de fonctionnement
3. Terminologie
4. Menu principal
5. Création d'un réseau
6. Ajout des appareils
7. Création des connexions
8. Test de connectivité
9. Simulation d'une panne
10. Diagnostic du réseau
11. Réparation du réseau
12. Sauvegarde et chargement
13. Réseau de démonstration
14. Comparaison des algorithmes
15. Exercices pratiques

---

## 1. Introduction

NetRescue Analyser est une application interactive développée en langage C permettant de créer, gérer, analyser et dépanner des réseaux informatiques virtuels.

L'application offre un environnement de simulation dans lequel l'utilisateur peut expérimenter différentes configurations réseau sans avoir besoin de matériel informatique supplémentaire.

L'utilisateur peut créer des routeurs, des commutateurs, des ordinateurs et des serveurs virtuels, établir des connexions entre eux et observer les conséquences d'une panne sur la connectivité du réseau.

### Point important

L'application ne communique pas avec de véritables équipements réseau.

Tout est simulé à l'intérieur du programme.

Il n'est donc pas nécessaire de disposer :

- D'une connexion Internet.
- D'un routeur physique.
- De plusieurs ordinateurs.
- De câbles Ethernet.
- De logiciels supplémentaires de simulation réseau.

Le réseau est représenté mathématiquement à l'aide d'une structure de données appelée **graphe**.

---

## 2. Principe de fonctionnement

Le fonctionnement général de l'application repose sur les étapes suivantes :

```text
          CREER UN RESEAU
                  |
                  v
        AJOUTER DES APPAREILS
                  |
                  v
       CONNECTER LES APPAREILS
                  |
                  v
        TESTER LA CONNECTIVITE
                  |
                  v
          SIMULER UNE PANNE
                  |
                  v
       DIAGNOSTIQUER LE RESEAU
                  |
                  v
          REPARER LE RESEAU
                  |
                  v
       VERIFIER LA CONNECTIVITE
```

L'utilisateur contrôle chaque étape à partir d'un menu interactif.

### Exemple

Imaginons une salle informatique contenant :

- Un routeur.
- Un commutateur.
- Deux ordinateurs.
- Un serveur.

Le réseau pourrait être représenté de la manière suivante :

```text
                   Router1
                      |
                   Switch1
                 /    |    \
                /     |     \
              PC1    PC2   Server1
```

Si le commutateur Switch1 tombe en panne, les ordinateurs et le serveur ne pourront plus communiquer à travers celui-ci.

NetRescue permet de simuler cette situation, d'identifier les appareils affectés et de restaurer la connectivité.

---

## 3. Terminologie

| Terme | Définition simple |
|---|---|
| Réseau | Ensemble d'appareils connectés entre eux |
| Appareil | Élément appartenant au réseau |
| Routeur | Équipement permettant normalement de relier plusieurs réseaux |
| Commutateur (Switch) | Équipement reliant plusieurs appareils d'un réseau |
| Ordinateur | Appareil utilisé par un utilisateur |
| Serveur | Appareil fournissant normalement des services |
| Connexion | Liaison entre deux appareils |
| Latence | Temps simulé nécessaire pour traverser une connexion |
| Milliseconde (ms) | Un millième de seconde |
| Chemin | Suite d'appareils reliés entre eux |
| Saut | Traversée d'une connexion |
| En ligne | Appareil opérationnel |
| Hors ligne | Appareil désactivé |
| Accessible | Un chemin disponible existe vers cet appareil |
| Inaccessible | Aucun chemin disponible n'existe |
| Graphe | Représentation mathématique des appareils et de leurs connexions |
| Sommet | Élément représentant un appareil |
| Arête | Élément représentant une connexion |
| Poids | Valeur numérique associée à une arête |

Dans notre application, les différents types d'appareils servent principalement à décrire les équipements. Ils suivent tous les mêmes règles de parcours du graphe.

### Qu'est-ce que la latence ?

Considérons la connexion suivante :

```text
Ordinateur -------- 10 ms -------- Serveur
```

La valeur `10` représente le coût simulé de cette connexion.

Considérons maintenant :

```text
PC1 ----- 10ms ----- Switch1 ----- 5ms ----- Server1
```

La latence totale est :

```text
10 + 5 = 15 ms
```

Le nombre de sauts est :

```text
2 connexions = 2 sauts
```

Plus la latence totale est faible, plus le chemin est rapide dans notre simulation.

---

## 4. Menu principal

Au lancement de l'application, le menu principal apparaît.

| Option | Fonctionnalité | Utilisation |
|---:|---|---|
| 1 | Créer un réseau | Commencer une nouvelle configuration |
| 2 | Gérer les appareils | Ajouter, supprimer ou afficher des appareils |
| 3 | Gérer les connexions | Connecter ou déconnecter des appareils |
| 4 | Afficher le réseau | Consulter la configuration actuelle |
| 5 | Recherche de chemins | Tester la connectivité et calculer des chemins |
| 6 | Diagnostic | Identifier les problèmes de connectivité |
| 7 | Simulation de pannes | Introduire ou réparer des pannes |
| 8 | Réseau de démonstration | Charger un réseau prédéfini |
| 9 | Sauvegarde | Enregistrer le réseau dans un fichier |
| 10 | Chargement | Récupérer un réseau sauvegardé |
| 0 | Quitter | Fermer l'application |

### Règles de navigation

- Entrer le numéro correspondant à l'option souhaitée.
- Appuyer sur ENTRÉE pour confirmer.
- Entrer `0` dans un sous-menu pour revenir au menu précédent.
- Les identifiants des appareils commencent à `1`.
- Les noms des appareils ne doivent pas contenir d'espaces.
- La latence doit être comprise entre `1` et `999` millisecondes.
- Le réseau peut contenir au maximum 20 appareils.

> Attention : charger un autre réseau remplace la configuration actuellement présente en mémoire. Pensez à sauvegarder votre travail si nécessaire.

---

# 5. Création de notre premier réseau — MyNetwork

Cette partie explique comment construire manuellement un réseau complet.

Il est recommandé de suivre toutes les étapes avec l'application ouverte.

## 5.1. Objectif

Nous souhaitons créer le réseau suivant :

```text
                    Router1
                       |
                     10ms
                       |
                    Switch1
                  /    |    \
                5ms   7ms   3ms
                /      |      \
              PC1     PC2    Server1
```

Notre réseau contiendra cinq appareils et quatre connexions.

### Liste des appareils

| ID | Nom | Type |
|---:|---|---|
| 1 | Router1 | Routeur |
| 2 | Switch1 | Commutateur |
| 3 | PC1 | Ordinateur |
| 4 | PC2 | Ordinateur |
| 5 | Server1 | Serveur |

### Liste des connexions

| Premier appareil | Deuxième appareil | Latence |
|---|---|---:|
| Router1 | Switch1 | 10 ms |
| Switch1 | PC1 | 5 ms |
| Switch1 | PC2 | 7 ms |
| Switch1 | Server1 | 3 ms |

---

## 5.2. Étape 1 — Créer le réseau

Dans le menu principal, choisir :

```text
[1] Creer un nouveau reseau
```

Saisir :

```text
Entrez le nom du reseau : MyNetwork
```

Résultat attendu :

```text
[SUCCES] Reseau cree avec succes.
```

Le menu principal indique maintenant :

```text
Reseau actuel : MyNetwork
Appareils     : 0 / 20
```

Le réseau a été créé, mais il ne contient encore aucun appareil.

---

# 6. Ajout des appareils

## 6.1. Ajouter le premier appareil

À partir du menu principal, sélectionner :

```text
[2] Gerer les appareils
```

Puis :

```text
[1] Ajouter un appareil
```

L'application propose cinq types d'appareils.

```text
[1] Routeur
[2] Commutateur
[3] Ordinateur
[4] Serveur
[5] Imprimante
```

Saisir :

```text
Type d'appareil : 1
Nom de l'appareil : Router1
```

Résultat attendu :

```text
[SUCCES] Appareil ajoute avec succes.

ID de l'appareil : 1
```

Nous avons maintenant notre premier appareil.

```text
          Router1
```

## 6.2. Ajouter les autres appareils

Répéter la même opération avec les informations suivantes :

| Appareil | Option d'ajout | Type | Nom à saisir |
|---|---:|---:|---|
| Routeur | 1 | 1 | Router1 |
| Commutateur | 1 | 2 | Switch1 |
| Ordinateur | 1 | 3 | PC1 |
| Ordinateur | 1 | 3 | PC2 |
| Serveur | 1 | 4 | Server1 |

Router1 ayant déjà été ajouté, commencer par Switch1.

Après avoir ajouté tous les appareils, sélectionner :

```text
[3] Afficher les appareils
```

Résultat attendu :

```text
ID    NOM           TYPE           ETAT
------------------------------------------
1     Router1       Routeur        EN LIGNE
2     Switch1       Commutateur    EN LIGNE
3     PC1           Ordinateur     EN LIGNE
4     PC2           Ordinateur     EN LIGNE
5     Server1       Serveur        EN LIGNE
```

À ce stade, le réseau ressemble à ceci :

```text
 Router1       Switch1       PC1

        PC2          Server1
```

Les appareils existent, mais ils ne sont pas encore connectés.

Entrer `0` pour revenir au menu principal.

---

# 7. Création des connexions

## 7.1. Connecter Router1 à Switch1

Dans le menu principal, sélectionner :

```text
[3] Gerer les connexions
```

Le sous-menu suivant apparaît :

```text
[1] Ajouter ou modifier une connexion
[2] Supprimer une connexion
[3] Afficher les connexions
[4] Afficher la matrice d'adjacence

[0] Retour
```

Sélectionner l'option `1`.

Saisir :

```text
ID de l'appareil source : 1

ID de l'appareil destination : 2

Latence en ms (1-999) : 10
```

Résultat attendu :

```text
[SUCCES] Connexion enregistree.

Router1 <--- 10 ms ---> Switch1
```

Notre réseau devient :

```text
Router1 -------- 10ms -------- Switch1

    PC1          PC2          Server1
```

La connexion est bidirectionnelle.

Il n'est donc pas nécessaire de connecter une seconde fois Switch1 à Router1.

## 7.2. Créer les connexions restantes

Répéter l'opération selon le tableau suivant :

| Connexion | ID source | ID destination | Latence |
|---|---:|---:|---:|
| Router1 → Switch1 | 1 | 2 | 10 |
| Switch1 → PC1 | 2 | 3 | 5 |
| Switch1 → PC2 | 2 | 4 | 7 |
| Switch1 → Server1 | 2 | 5 | 3 |

La première connexion ayant déjà été créée, continuer avec la deuxième.

Après avoir établi les quatre connexions, sélectionner :

```text
[3] Afficher les connexions
```

Résultat attendu :

```text
Router1 <-- 10 ms --> Switch1 [ACTIVE]

Switch1 <-- 5 ms --> PC1 [ACTIVE]

Switch1 <-- 7 ms --> PC2 [ACTIVE]

Switch1 <-- 3 ms --> Server1 [ACTIVE]

Nombre total de connexions : 4
```

Notre réseau est maintenant complet.

```text
                    Router1
                       |
                     10ms
                       |
                    Switch1
                  /    |    \
                5ms   7ms   3ms
                /      |      \
              PC1     PC2    Server1
```

## 7.3. Afficher le réseau

Revenir au menu principal et sélectionner l'option `4`.

L'application affiche :

- Le nom du réseau.
- Le nombre d'appareils.
- La liste des appareils.
- La liste des connexions.
- La matrice d'adjacence pondérée.

La matrice obtenue doit être :

```text
          1    2    3    4    5

    1     0   10    0    0    0
    2    10    0    5    7    3
    3     0    5    0    0    0
    4     0    7    0    0    0
    5     0    3    0    0    0
```

### Comment lire cette matrice ?

À l'intersection de la ligne `2` et de la colonne `3`, nous trouvons la valeur `5`.

Cela signifie que l'appareil d'identifiant 2 (Switch1) est connecté à l'appareil d'identifiant 3 (PC1) avec une latence de 5 ms.

Une valeur nulle signifie qu'il n'existe aucune connexion directe.

Cela ne signifie pas nécessairement qu'il est impossible de communiquer : un chemin indirect peut exister.

---

# 8. Test de connectivité

Dans le menu principal, sélectionner :

```text
[5] Centre de recherche de chemins
```

Le sous-menu suivant apparaît :

```text
[1] Tester la connectivite
[2] Chemin avec le moins de sauts (BFS)
[3] Chemin de latence minimale (Dijkstra)
[4] Comparer les deux algorithmes

[0] Retour
```

## 8.1. Tester la connectivité entre PC1 et Server1

Sélectionner l'option `1`.

Saisir :

```text
ID source : 3

ID destination : 5
```

Résultat attendu :

```text
[SUCCES] Les appareils sont connectes.
```

Pourquoi ?

Parce que le chemin suivant existe :

```text
PC1 → Switch1 → Server1
```

## 8.2. Rechercher un chemin avec BFS

Sélectionner l'option `2`.

Utiliser les mêmes identifiants.

```text
Source : 3
Destination : 5
```

Résultat attendu :

```text
[SUCCES] Chemin trouve !

[PC1] --5ms--> [Switch1] --3ms--> [Server1]

Nombre de sauts : 2
Latence totale  : 8 ms
```

### Explication

```text
PC1 → Switch1      = 5 ms

Switch1 → Server1 = 3 ms
```

Donc :

```text
Latence totale = 5 + 3 = 8 ms
```

## 8.3. Rechercher un chemin avec Dijkstra

Sélectionner l'option `3` avec les mêmes identifiants.

Résultat attendu :

```text
[PC1] --5ms--> [Switch1] --3ms--> [Server1]

Nombre de sauts : 2
Latence totale  : 8 ms
```

### Pourquoi les deux algorithmes donnent-ils le même résultat ?

Parce qu'il n'existe qu'un seul chemin simple entre ces deux appareils dans notre réseau actuel.

Nous utiliserons plus tard le réseau de démonstration pour observer une différence entre les deux algorithmes.

### Tests supplémentaires

| Source | Destination | Chemin attendu | Latence |
|---|---|---|---:|
| PC1 | PC2 | PC1 → Switch1 → PC2 | 12 ms |
| PC1 | Router1 | PC1 → Switch1 → Router1 | 15 ms |
| PC2 | Server1 | PC2 → Switch1 → Server1 | 10 ms |
| Router1 | Server1 | Router1 → Switch1 → Server1 | 13 ms |

---

# 9. Simulation d'une panne

## 9.1. Simuler une panne d'appareil

Dans le menu principal, sélectionner :

```text
[7] Simulation de pannes et reparation
```

Puis :

```text
[1] Desactiver un appareil
```

Saisir :

```text
ID de l'appareil : 2
```

Nous venons de désactiver Switch1.

### Avant la panne

```text
                    Router1
                       |
                    Switch1
                   /   |   \
                 PC1  PC2  Server1
```

### Après la panne

```text
                    Router1
                       X

                    Switch1
                  [HORS LIGNE]

                    X  X  X
                   /   |   \
                 PC1  PC2  Server1
```

Répéter le test de connectivité entre PC1 et Server1.

Résultat attendu :

```text
[ECHEC] Les appareils sont deconnectes.
```

Les ordinateurs sont toujours opérationnels individuellement, mais ils ne peuvent plus communiquer entre eux.

> **À retenir :** un appareil en ligne n'est pas nécessairement accessible.

## 9.2. Simuler une panne de câble

Restaurer d'abord le réseau.

```text
[7] Simulation de pannes et reparation
[5] Restaurer tout le reseau
```

Puis sélectionner :

```text
[3] Simuler une panne de cable
```

Saisir :

```text
Source : 2
Destination : 3
```

Nous simulons une panne du câble reliant Switch1 à PC1.

Le réseau devient :

```text
                    Router1
                       |
                    Switch1
                  /    |    \
                 X     |     \
                /      |      \
              PC1     PC2    Server1
```

Seul PC1 devient isolé.

| Test | Résultat attendu |
|---|---|
| PC1 → Router1 | Échec |
| PC1 → Server1 | Échec |
| PC2 → Router1 | Succès |
| PC2 → Server1 | Succès |

---

# 10. Diagnostic du réseau

Sélectionner dans le menu principal :

```text
[6] Lancer un diagnostic du reseau
```

L'application demande un appareil de référence.

Celui-ci représente le point de départ à partir duquel nous allons vérifier l'accessibilité des autres appareils.

Choisir Router1.

```text
ID de l'appareil de reference : 1
```

En supposant que seul le câble reliant Switch1 à PC1 est en panne, nous obtenons :

```text
DIAGNOSTIC DES APPAREILS

[REFERENCE]    Router1
[ACCESSIBLE]   Switch1
[INACCESSIBLE] PC1
[ACCESSIBLE]   PC2
[ACCESSIBLE]   Server1

DIAGNOSTIC DES CABLES

[ECHEC] Switch1 <--> PC1
```

Le rapport indique :

```text
Nombre total d'appareils : 5
Appareils en ligne       : 5
Appareils hors ligne     : 0
Cables en panne          : 1
Appareils accessibles    : 3 / 4

Taux de connectivite :

[###############-----] 75.0%

Etat global : AVERTISSEMENT
```

## Calcul du taux de connectivité

```text
                        Appareils accessibles
Connectivité = ------------------------------------- × 100
                   Nombre total d'appareils - 1
```

Dans notre exemple :

```text
Nombre total d'appareils = 5

Appareils accessibles = 3

Connectivité = 3 / 4 × 100

Connectivité = 75 %
```

Nous soustrayons un parce que l'appareil de référence n'a pas besoin de se joindre lui-même.

### Classification

| Condition | État |
|---|---|
| 100 % et aucun câble en panne | Bon état |
| Au moins 75 % dans les autres cas | Avertissement |
| Au moins 50 % dans les autres cas | Dégradé |
| Moins de 50 % | Critique |

Cet indicateur a été défini pour notre projet pédagogique. Il ne correspond pas à une norme officielle de mesure des performances réseau.

---

# 11. Réparation du réseau

Trois possibilités sont proposées.

### Réactiver un appareil

```text
Menu principal
    └── [7] Simulation de pannes
            └── [2] Reactiver un appareil
```

### Restaurer un câble

```text
Menu principal
    └── [7] Simulation de pannes
            └── [4] Restaurer un cable
```

### Restaurer tout le réseau

```text
Menu principal
    └── [7] Simulation de pannes
            └── [5] Restaurer tout le reseau
```

Cette dernière option :

- Réactive tous les appareils.
- Répare toutes les pannes de câbles simulées.
- Conserve les latences originales.
- Ne recrée pas les connexions supprimées définitivement.

Relancer le diagnostic.

Résultat attendu :

```text
Appareils accessibles : 4 / 4

Taux de connectivite :

[####################] 100.0%

Etat global : BON ETAT
```

---

# 12. Sauvegarde et chargement

## Sauvegarder le réseau

Sélectionner :

```text
[9] Sauvegarder le reseau
```

Un fichier nommé `network.txt` est créé dans le répertoire de travail du programme.

Pour MyNetwork, son contenu ressemble à ceci :

```text
MyNetwork
5
Router1 1 1
Switch1 2 1
PC1 3 1
PC2 3 1
Server1 4 1
0 10 0 0 0
10 0 5 7 3
0 5 0 0 0
0 7 0 0 0
0 3 0 0 0
```

Le fichier conserve :

- Le nom du réseau.
- Les appareils.
- Leurs types.
- Leurs états.
- Les connexions.
- Les latences.
- Les pannes simulées.

## Charger un réseau

Fermer puis relancer l'application.

Sélectionner :

```text
[10] Charger un reseau sauvegarde
```

La configuration précédente sera récupérée.

Attention : une nouvelle sauvegarde remplace le contenu précédent de `network.txt`. La fermeture du programme n'effectue pas de sauvegarde automatique.

---

# 13. Réseau de démonstration

L'application contient un réseau prédéfini nommé `UniversityLab`.

Il est spécialement conçu pour démontrer la différence entre BFS et Dijkstra.

Sélectionner :

```text
[8] Charger le reseau de demonstration
```

Le réseau suivant est automatiquement créé :

```text
                  PC1           PC2
                   |             |
                  2ms           3ms
                    \           /
                       Router1
                      /       \
                   50ms       5ms
                    /           \
                SwitchA        SwitchB
                   |              |
                  40ms           10ms
                   |              |
                   |           SwitchC
                    \            /
                     \         5ms
                       Server1
```

### Identifiants des appareils

| ID | Appareil |
|---:|---|
| 1 | Router1 |
| 2 | SwitchA |
| 3 | SwitchB |
| 4 | SwitchC |
| 5 | Server1 |
| 6 | PC1 |
| 7 | PC2 |

Deux chemins différents permettent de relier Router1 à Server1.

### Premier chemin

```text
Router1 ----50ms---- SwitchA ----40ms---- Server1

Latence totale : 90 ms
Nombre de sauts : 2
```

### Deuxième chemin

```text
Router1 --5ms-- SwitchB --10ms-- SwitchC --5ms-- Server1

Latence totale : 20 ms
Nombre de sauts : 3
```

Le deuxième chemin possède davantage de connexions, mais une latence totale plus faible.

---

# 14. Comparaison de BFS et Dijkstra

Sélectionner :

```text
[5] Centre de recherche de chemins
[4] Comparer les deux algorithmes
```

Saisir :

```text
Source : 1

Destination : 5
```

Résultats attendus :

| Algorithme | Chemin sélectionné | Sauts | Latence |
|---|---|---:|---:|
| BFS | Router1 → SwitchA → Server1 | 2 | 90 ms |
| Dijkstra | Router1 → SwitchB → SwitchC → Server1 | 3 | 20 ms |

```text
Latence economisee : 70 ms

Reduction de latence : 77.78%
```

### Pourquoi les résultats sont-ils différents ?

- BFS minimise le nombre de connexions traversées.
- Dijkstra minimise la somme des poids des connexions.

Les deux algorithmes sont corrects : ils répondent simplement à deux objectifs différents.

> **Le chemin comportant le moins de connexions n'est pas nécessairement celui qui possède la latence la plus faible.**

C'est l'une des principales conclusions de notre projet.

---

# 15. Exercices pratiques

Avant la soutenance, chaque membre du binôme doit être capable de réaliser seul les opérations suivantes :

- [ ] Créer un réseau nommé MyNetwork.
- [ ] Ajouter cinq appareils.
- [ ] Connecter les appareils.
- [ ] Afficher la matrice d'adjacence.
- [ ] Tester la connectivité.
- [ ] Exécuter BFS.
- [ ] Exécuter Dijkstra.
- [ ] Simuler une panne d'appareil.
- [ ] Simuler une panne de câble.
- [ ] Générer un diagnostic.
- [ ] Restaurer le réseau.
- [ ] Sauvegarder le réseau.
- [ ] Charger une sauvegarde.
- [ ] Comparer BFS et Dijkstra sur le réseau de démonstration.

---

**Fin du guide d'utilisation.**

---

