# 🎤 DOCUMENT 2 — `02-GUIDE-SOUTENANCE.md`

# NetRescue Analyser — Guide de présentation et de soutenance

> **Nombre de présentateurs :** 2  
> **Durée recommandée :** 10 à 12 minutes  
> **Nombre de diapositives conseillé :** 10  
> **Objectif :** Présenter le projet, démontrer ses fonctionnalités et défendre les choix techniques.

---

# 1. Objectif de la soutenance

L'objectif principal est de démontrer notre maîtrise des notions étudiées en programmation C :

- Les variables.
- Les conditions.
- Les boucles.
- Les fonctions.
- Les tableaux.
- Les tableaux à deux dimensions.
- Les structures.
- Les pointeurs.
- La manipulation des fichiers.
- Les graphes.
- Les files.
- Les algorithmes de recherche de chemins.

Le projet représente une application pratique de ces connaissances.

Nous ne cherchons pas à démontrer une maîtrise avancée de l'administration des réseaux informatiques.

---

# 2. Comment définir notre projet ?

Les deux étudiants doivent être capables de répondre immédiatement à cette question.

## Définition courte

> NetRescue Analyser est une application développée en langage C permettant de construire des réseaux informatiques virtuels, de simuler des pannes et d'analyser leur connectivité à l'aide d'algorithmes de graphes.

## Définition détaillée

> NetRescue Analyser est un système interactif de simulation et de diagnostic de réseaux informatiques reposant sur l'utilisation de graphes pondérés non orientés. Les appareils sont représentés par des sommets, les connexions par des arêtes et les latences par les poids des arêtes. L'application utilise les algorithmes BFS et Dijkstra afin d'analyser la connectivité et de rechercher des chemins selon différents critères d'optimisation.

## Problématique proposée

> Comment représenter un réseau informatique en langage C et analyser sa connectivité à l'aide de la théorie des graphes, tout en permettant la simulation et la résolution de pannes ?

---

# 3. Répartition des responsabilités

## Étudiant 1 — Architecture et gestion du réseau

Il présente :

- L'introduction.
- La problématique.
- Les objectifs du projet.
- Les structures de données.
- La création du réseau.
- La gestion des appareils.
- La gestion des connexions.
- La simulation des pannes.
- La manipulation des fichiers.

## Étudiant 2 — Algorithmes et diagnostic

Il présente :

- La représentation par un graphe.
- La matrice d'adjacence.
- L'algorithme BFS.
- L'algorithme de Dijkstra.
- La comparaison des algorithmes.
- La recherche de chemins alternatifs.
- Le diagnostic du réseau.
- La complexité algorithmique.
- La conclusion.

## Responsabilités communes

Les deux étudiants doivent comprendre :

- Le fonctionnement général de l'application.
- Les trois structures principales.
- L'utilisation des pointeurs.
- La différence entre BFS et Dijkstra.
- La représentation des pannes.
- Le scénario complet de démonstration.

---

# 4. Plan de la présentation PowerPoint

| Diapositive | Titre | Présentateur | Durée |
|---:|---|---|---:|
| 1 | Introduction | Étudiant 1 | 30 s |
| 2 | Problématique et objectifs | Étudiant 1 | 45 s |
| 3 | Fonctionnalités principales | Étudiant 1 | 45 s |
| 4 | Structures de données | Étudiant 1 | 60 s |
| 5 | Représentation par un graphe | Étudiant 2 | 60 s |
| 6 | BFS et Dijkstra | Étudiant 2 | 90 s |
| 7 | Simulation des pannes | Étudiant 1 | 45 s |
| 8 | Démonstration pratique | Binôme | 4 à 5 min |
| 9 | Complexité et limites | Étudiant 2 | 45 s |
| 10 | Conclusion et perspectives | Binôme | 30 s |

---

# 5. Discours complet de la soutenance

Les paragraphes suivants proposent une formulation naturelle pour chaque diapositive.

Il n'est pas nécessaire de les apprendre mot pour mot. L'objectif est de comprendre les idées et de les expliquer avec ses propres mots.

---

## Diapositive 1 — Introduction

### Contenu de la diapositive

```text
              NETRESCUE ANALYSER

       Système de simulation et de diagnostic
              de réseaux informatiques

            Développé en langage C

                 Réalisé par :

                Étudiant 1
                Étudiant 2
```

### 🎤 Étudiant 1

> Bonjour à toutes et à tous.
>
> Aujourd'hui, nous avons le plaisir de vous présenter notre projet intitulé NetRescue Analyser, une application interactive de simulation et de diagnostic de réseaux informatiques développée en langage C.
>
> Ce projet nous a permis de mettre en pratique plusieurs notions étudiées au cours de cette année, notamment les structures, les pointeurs, les tableaux, la manipulation des fichiers ainsi que certaines structures de données et certains algorithmes de graphes.

---

## Diapositive 2 — Problématique et objectifs

### Contenu de la diapositive

**Problématique :**

Comment représenter et analyser la connectivité d'un réseau informatique à l'aide du langage C et de la théorie des graphes ?

**Objectifs :**

- Construire des réseaux virtuels.
- Représenter les appareils et leurs connexions.
- Rechercher des chemins optimaux.
- Identifier les problèmes de connectivité.
- Simuler et réparer des pannes.

### 🎤 Étudiant 1

> Nous avons choisi ce sujet parce que les réseaux informatiques peuvent naturellement être représentés à l'aide de graphes.
>
> Cela nous a donné l'occasion de combiner les connaissances acquises dans le module de programmation en langage C avec celles du module de structures de données.
>
> Notre objectif était de développer une application permettant à l'utilisateur de construire un réseau virtuel, d'expérimenter différentes configurations et d'observer les conséquences d'une panne sur la connectivité du réseau.

---

## Diapositive 3 — Fonctionnalités principales

### Contenu de la diapositive

```text
Créer un réseau
       ↓
Ajouter des appareils
       ↓
Établir des connexions
       ↓
Rechercher des chemins
       ↓
Simuler des pannes
       ↓
Diagnostiquer le réseau
       ↓
Restaurer la connectivité
```

### 🎤 Étudiant 1

> Le fonctionnement de notre application repose sur plusieurs étapes.
>
> L'utilisateur commence par créer un réseau et y ajouter différents appareils tels que des routeurs, des commutateurs, des ordinateurs ou des serveurs.
>
> Il établit ensuite des connexions entre ces appareils en attribuant une valeur de latence à chaque connexion.
>
> Une fois le réseau construit, il peut tester sa connectivité, rechercher différents chemins, simuler des pannes et générer un rapport de diagnostic.

---

## Diapositive 4 — Structures de données

### Contenu de la diapositive

```c
typedef struct
{
    char name[30];
    int type;
    int online;

} Device;
```

```c
typedef struct
{
    char name[30];
    Device devices[20];
    int matrix[20][20];
    int count;

} Network;
```

### 🎤 Étudiant 1

> Afin d'organiser les informations de notre application, nous avons utilisé plusieurs structures.
>
> La première structure, appelée Device, représente un appareil individuel. Elle contient le nom de l'appareil, son type ainsi que son état de fonctionnement.
>
> La deuxième structure, appelée Network, représente l'ensemble du réseau. Elle contient notamment un tableau d'appareils, une matrice d'adjacence ainsi qu'une variable indiquant le nombre d'appareils présents.
>
> Cette organisation nous permet de regrouper toutes les informations relatives au réseau dans une seule structure.

### Transition vers l'étudiant 2

> Pour expliquer comment les connexions entre les différents appareils sont représentées, je laisse maintenant la parole à mon binôme.

---

## Diapositive 5 — Représentation du réseau par un graphe

### Contenu de la diapositive

```text
                A
               / \
            5 /   \ 10
             /     \
            B---3---C
```

```text
      A    B    C

A     0    5   10
B     5    0    3
C    10    3    0
```

### 🎤 Étudiant 2

> Pour représenter notre réseau, nous avons choisi d'utiliser un graphe pondéré non orienté.
>
> Chaque appareil correspond à un sommet du graphe, tandis que chaque connexion correspond à une arête.
>
> Nous attribuons également un poids à chaque arête. Ce poids représente la latence simulée de la connexion, exprimée en millisecondes.
>
> Pour stocker ce graphe en langage C, nous avons utilisé une matrice d'adjacence, représentée par un tableau à deux dimensions.
>
> Comme notre graphe est non orienté, la matrice d'adjacence est symétrique.

### Si l'enseignant demande pourquoi la matrice est symétrique

> Parce que nous supposons qu'une connexion entre deux appareils fonctionne dans les deux sens avec la même latence. Ainsi, si A est connecté à B, alors B est également connecté à A.

---

## Diapositive 6 — BFS et Dijkstra

### Contenu de la diapositive

| Critère | BFS | Dijkstra |
|---|---|---|
| Objectif | Minimiser les sauts | Minimiser la latence |
| Principe | Parcours en largeur | Sélection de la distance minimale |
| Structure principale | File | Tableaux de distances |
| Poids des arêtes | Ignorés pour le choix du chemin | Pris en compte |
| Complexité dans notre projet | O(V²) | O(V²) |

### 🎤 Étudiant 2

> Afin d'analyser la connectivité de notre réseau, nous avons implémenté deux algorithmes de recherche de chemins.
>
> Le premier est BFS, également appelé parcours en largeur. Cet algorithme explore les sommets du graphe niveau par niveau à l'aide d'une file. Il permet de déterminer un chemin contenant le minimum d'arêtes.
>
> Le deuxième est l'algorithme de Dijkstra. Contrairement à BFS, il prend en considération les poids associés aux différentes connexions afin de déterminer le chemin dont le coût total est minimal.
>
> Dans notre application, ce coût représente la latence totale.
>
> Nous avons choisi d'implémenter les deux algorithmes afin de démontrer que le chemin comportant le moins de connexions n'est pas nécessairement celui qui possède la latence la plus faible.

### Phrase essentielle à retenir

> BFS minimise le nombre d'arêtes, tandis que Dijkstra minimise la somme de leurs poids.

---

## Diapositive 7 — Simulation de pannes

### Contenu de la diapositive

```text
Fonctionnement normal

A -------- B -------- C


Panne d'appareil

A -------- X -------- C


Panne de connexion

A ----X--- B -------- C
```

### 🎤 Étudiant 1

> Une autre fonctionnalité importante de notre application est la simulation des pannes.
>
> Nous distinguons deux types de pannes : les pannes d'appareils et les pannes de connexions.
>
> Une panne d'appareil rend le sommet correspondant indisponible, tandis qu'une panne de connexion affecte uniquement une arête du graphe.
>
> Au lieu de supprimer définitivement ces éléments, nous conservons leurs informations afin de pouvoir restaurer la configuration initiale du réseau.

### Transition vers la démonstration

> Après avoir présenté le fonctionnement théorique de notre application, nous allons maintenant passer à une démonstration pratique.

---

# 6. Démonstration pratique — Instructions détaillées

C'est la partie la plus importante de la soutenance.

La démonstration est divisée en sept étapes.

1. Création manuelle d'un réseau.
2. Chargement du réseau de démonstration.
3. Comparaison de BFS et Dijkstra.
4. Simulation d'une première panne.
5. Simulation d'une déconnexion complète.
6. Diagnostic et restauration.
7. Sauvegarde.

Dans les instructions suivantes :

```text
5 → 4 → 1 → 5
```

Signifie qu'il faut saisir successivement les valeurs indiquées, en confirmant avec ENTRÉE.

Il faut revenir au menu principal avec `0` entre les séquences indépendantes.

---

## Étape 1 — Montrer la création manuelle d'un réseau

**Présentateur : Étudiant 1**  
**Durée : 45 secondes**

Lancer l'application.

Sélectionner :

```text
[1] Creer un nouveau reseau
```

Saisir :

```text
ReseauClasse
```

Ajouter un premier appareil :

```text
[2] Gerer les appareils
[1] Ajouter un appareil
[1] Routeur

Nom : Router1
```

Ajouter un deuxième appareil :

```text
[1] Ajouter un appareil
[2] Commutateur

Nom : Switch1
```

Revenir au menu principal.

Créer une connexion :

```text
[3] Gerer les connexions
[1] Ajouter ou modifier une connexion

Source : 1
Destination : 2
Latence : 10
```

### 🎤 Étudiant 1

> Nous allons commencer par montrer comment un utilisateur peut construire manuellement son réseau.
>
> Tout d'abord, nous créons un nouveau réseau en lui attribuant un nom.
>
> Ensuite, nous ajoutons les appareils en sélectionnant leur type et en précisant leur nom.
>
> Enfin, nous établissons une connexion entre les deux appareils en indiquant leurs identifiants et la latence souhaitée.

### Résultat à montrer

```text
Router1 <--- 10 ms ---> Switch1
```

Il n'est pas nécessaire de construire manuellement les sept appareils du réseau de démonstration.

---

## Étape 2 — Charger le réseau de démonstration

**Présentateur : Étudiant 1**  
**Durée : 30 secondes**

Revenir au menu principal.

Saisir :

```text
8
```

### 🎤 Étudiant 1

> Afin d'éviter de consacrer trop de temps à la création manuelle d'un réseau plus complexe, nous avons intégré une configuration de démonstration prédéfinie.
>
> Ce réseau contient sept appareils et plusieurs chemins possibles entre le routeur et le serveur.

Montrer la topologie :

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

### Identifiants à retenir absolument

| ID | Appareil |
|---:|---|
| **1** | **Router1** |
| **2** | **SwitchA** |
| **3** | **SwitchB** |
| 4 | SwitchC |
| **5** | **Server1** |
| 6 | PC1 |
| 7 | PC2 |

Sélectionner ensuite l'option `4`.

### 🎤 Étudiant 1

> Nous pouvons maintenant consulter la configuration complète du réseau, notamment la liste des appareils, leurs états, les connexions établies ainsi que la matrice d'adjacence correspondante.

### Transition

> Nous allons maintenant comparer les résultats obtenus par nos deux algorithmes de recherche de chemins.

---

## Étape 3 — Comparer BFS et Dijkstra

**Présentateur : Étudiant 2**  
**Durée : 60 à 90 secondes**

Sélectionner :

```text
5 → 4 → 1 → 5
```

Ce qui correspond à :

```text
Centre de recherche de chemins
            ↓
Comparer les deux algorithmes
            ↓
         Router1
            ↓
         Server1
```

### 🎤 Étudiant 2 — Avant l'affichage des résultats

> Nous allons rechercher un chemin entre Router1 et Server1.
>
> Le premier algorithme cherchera à minimiser le nombre de connexions, tandis que le deuxième cherchera à minimiser la latence totale.

### Résultat de BFS

```text
Router1 → SwitchA → Server1

Nombre de sauts : 2
Latence totale  : 90 ms
```

### 🎤 Étudiant 2

> Comme nous pouvons le constater, BFS a sélectionné le chemin passant par SwitchA, car celui-ci contient seulement deux connexions.
>
> Cependant, ces connexions possèdent respectivement des latences de 50 et 40 millisecondes, ce qui donne une latence totale de 90 millisecondes.

### Résultat de Dijkstra

```text
Router1 → SwitchB → SwitchC → Server1

Nombre de sauts : 3
Latence totale  : 20 ms
```

### 🎤 Étudiant 2

> L'algorithme de Dijkstra a choisi un autre chemin passant par SwitchB et SwitchC.
>
> Bien que ce chemin contienne trois connexions, leurs latences respectives sont de 5, 10 et 5 millisecondes.
>
> La latence totale est donc de seulement 20 millisecondes.

### Comparaison finale

```text
Algorithme      Sauts       Latence
--------------------------------------
BFS             2           90 ms
Dijkstra        3           20 ms

Latence economisee   : 70 ms
Reduction de latence : 77.78%
```

### 🎤 Étudiant 2

> Cette comparaison démontre que la minimisation du nombre de connexions ne garantit pas nécessairement une latence minimale.
>
> Dans cet exemple, l'utilisation de Dijkstra permet de réduire la latence simulée d'environ 77,78 %.

---

## Étape 4 — Simuler une première panne

**Présentateur : Étudiant 1**

Sélectionner :

```text
7 → 1 → 3
```

Cette opération désactive SwitchB.

### 🎤 Étudiant 1

> Nous allons maintenant simuler la panne de SwitchB, qui faisait partie du chemin optimal précédemment obtenu par Dijkstra.

Le réseau devient :

```text
                       Router1
                      /       \
                   50ms        X
                    /           \
                SwitchA        SwitchB
                   |         HORS LIGNE
                  40ms           X
                   |              |
                   |           SwitchC
                    \            /
                     \         5ms
                       Server1
```

### 🎤 Étudiant 1

> L'appareil reste enregistré dans la structure du réseau, mais il n'est désormais plus considéré comme disponible par les algorithmes de recherche de chemins.

### Étudiant 2 — Relancer Dijkstra

```text
5 → 3 → 1 → 5
```

Résultat attendu :

```text
Router1 → SwitchA → Server1

Latence totale : 90 ms
```

### 🎤 Étudiant 2

> Puisque le chemin optimal précédent n'est plus disponible, l'algorithme de Dijkstra recherche le meilleur chemin parmi les connexions restantes.
>
> Le serveur reste accessible grâce à l'existence d'un chemin alternatif. Cependant, la latence totale passe de 20 à 90 millisecondes.

### Notion démontrée

**La redondance :** l'existence de plusieurs chemins permet de maintenir la connectivité malgré certaines pannes.

---

## Étape 5 — Simuler une déconnexion complète

SwitchB étant déjà hors ligne, nous allons également désactiver SwitchA.

```text
7 → 1 → 2
```

### 🎤 Étudiant 1

> Nous allons maintenant désactiver SwitchA, ce qui rend indisponible le dernier chemin reliant le routeur au serveur.

Relancer Dijkstra :

```text
5 → 3 → 1 → 5
```

Résultat attendu :

```text
[ECHEC] Aucun chemin disponible.
```

### 🎤 Étudiant 2

> Comme prévu, le serveur est maintenant inaccessible, car les deux chemins possibles contiennent un appareil hors ligne.

---

## Étape 6 — Diagnostic et restauration

Lancer un diagnostic :

```text
6 → 1
```

Résultat attendu :

```text
Nombre total d'appareils : 7
Appareils en ligne       : 5
Appareils hors ligne     : 2
Cables en panne          : 0
Appareils accessibles    : 2 / 6

Taux de connectivite :

[######--------------] 33.3%

Etat global : CRITIQUE
```

### 🎤 Étudiant 1

> La fonction de diagnostic permet d'identifier les appareils hors ligne et de déterminer les appareils qui restent accessibles depuis notre appareil de référence.
>
> Dans cette configuration, seuls deux appareils parmi les six destinations possibles sont encore accessibles depuis Router1.
>
> Notre taux de connectivité est donc d'environ 33,3 %.

### Pourquoi exactement 33,3 % ?

```text
Router1 : appareil de référence

PC1      → Accessible
PC2      → Accessible
SwitchA  → Hors ligne
SwitchB  → Hors ligne
SwitchC  → Inaccessible
Server1  → Inaccessible

2 appareils accessibles sur 6.

2 / 6 × 100 = 33,33 %
```

### Restaurer le réseau

Sélectionner :

```text
7 → 5
```

Relancer le diagnostic :

```text
6 → 1
```

Résultat attendu :

```text
Appareils accessibles : 6 / 6

Taux de connectivite :

[####################] 100.0%

Etat global : BON ETAT
```

### 🎤 Étudiant 2

> Après la restauration des appareils défectueux, toutes les destinations redeviennent accessibles et le taux de connectivité revient à 100 %.
>
> La configuration originale du réseau ayant été conservée, il n'est pas nécessaire de recréer les appareils ni leurs connexions.

---

## Étape 7 — Sauvegarde et chargement

Sélectionner :

```text
9
```

### 🎤 Étudiant 1

> Enfin, nous avons implémenté un système de sauvegarde permettant de conserver la configuration du réseau entre plusieurs exécutions du programme.
>
> Les informations relatives aux appareils, aux connexions, aux latences et aux états de fonctionnement sont enregistrées dans un fichier texte.

Si le temps le permet :

1. Fermer l'application.
2. Relancer l'application.
3. Sélectionner `10`.
4. Afficher le réseau avec `4`.

### 🎤 Étudiant 1

> Le chargement de ce fichier permet à l'utilisateur de retrouver sa configuration précédente et de poursuivre son travail.

---

# 7. Dernières diapositives

## Diapositive 9 — Complexité et limites

| Opération | Complexité |
|---|---|
| Accès à une connexion | O(1) |
| BFS | O(V²) |
| Dijkstra | O(V²) |
| Diagnostic complet | O(V³) |
| Stockage du graphe | O(V²) |

### 🎤 Étudiant 2

> Dans notre implémentation, BFS et Dijkstra possèdent tous les deux une complexité temporelle de O(V²), en raison de l'utilisation d'une matrice d'adjacence.
>
> Nous avons choisi cette représentation car notre application est limitée à vingt appareils, ce qui rend sa consommation mémoire acceptable.
>
> Notre diagnostic complet possède actuellement une complexité de O(V³), puisqu'il effectue plusieurs parcours BFS.
>
> Une amélioration possible consisterait à déterminer tous les appareils accessibles à l'aide d'un seul parcours.

### Limites du projet

- Nombre maximal de 20 appareils.
- Interface en ligne de commande.
- Latences simulées.
- Comportement simplifié des appareils.
- Absence de communication avec des équipements physiques.

### Perspectives d'amélioration

- Développement d'une interface graphique.
- Gestion dynamique du nombre d'appareils.
- Utilisation de listes d'adjacence.
- Utilisation d'une file de priorité pour Dijkstra.
- Optimisation du diagnostic.

---

## Diapositive 10 — Conclusion

### 🎤 Étudiant 1

> Pour conclure, ce projet nous a permis de mettre en pratique plusieurs notions fondamentales de la programmation en langage C, notamment les structures, les pointeurs, les tableaux, les fonctions et la manipulation des fichiers.

### 🎤 Étudiant 2

> Il nous a également permis d'appliquer la théorie des graphes à travers l'implémentation des algorithmes BFS et Dijkstra, et de comprendre comment différents critères d'optimisation peuvent conduire à des résultats différents.

### Phrase finale

> Nous vous remercions pour votre attention et nous sommes maintenant prêts à répondre à vos questions.

---

# 8. Questions potentielles de l'enseignant

## Questions générales

### 1. Pourquoi avez-vous choisi ce projet ?

> Nous souhaitions combiner les connaissances acquises en programmation C et en structures de données dans une application pratique et interactive.

### 2. Votre application analyse-t-elle un véritable réseau ?

> Non. Il s'agit d'une simulation pédagogique qui représente la connectivité d'un réseau à l'aide d'un graphe.

### 3. Quelle est la fonctionnalité principale de votre projet ?

> La recherche et la comparaison de chemins à l'aide de BFS et Dijkstra, ainsi que l'analyse des conséquences des pannes sur la connectivité.

### 4. Quelle est la différence entre votre application et un simulateur professionnel ?

> Notre application se concentre uniquement sur la représentation du réseau sous forme de graphe et sur la connectivité. Elle ne reproduit pas les protocoles réseau ni la transmission réelle de paquets.

---

## Questions sur le langage C

### 5. Pourquoi avez-vous utilisé des structures ?

> Les structures permettent de regrouper plusieurs informations de types différents au sein d'un même type de données. Elles facilitent l'organisation et la manipulation des informations.

### 6. Pourquoi avez-vous utilisé des pointeurs ?

> Les pointeurs permettent aux fonctions d'accéder directement à la structure originale du réseau et de la modifier sans avoir à copier l'ensemble de ses données.

### 7. Pourquoi certaines fonctions utilisent-elles `const` ?

> Ces fonctions ont uniquement besoin de consulter les informations du réseau. Le mot-clé `const` empêche leur modification à travers le pointeur fourni.

### 8. Quelle est la différence entre `.` et `->` ?

> L'opérateur point permet d'accéder directement à un membre d'une structure, tandis que l'opérateur flèche permet d'accéder à un membre par l'intermédiaire d'un pointeur vers cette structure.

### 9. Pourquoi ne pas utiliser une liste chaînée ?

> Notre réseau possède une capacité maximale relativement petite. Les tableaux permettent un accès direct aux appareils par leur indice et simplifient la manipulation de la matrice d'adjacence.

### 10. Pourquoi ne pas utiliser l'allocation dynamique ?

> Nous avons choisi une taille maximale fixe afin de simplifier la gestion de la mémoire et de nous concentrer sur les algorithmes de graphes. L'allocation dynamique pourrait être intégrée dans une future version.

### 11. Pourquoi avoir utilisé des fonctions ?

> Les fonctions permettent de décomposer le programme en plusieurs tâches indépendantes, d'éviter la répétition du code et de faciliter sa maintenance.

### 12. Pourquoi utiliser `fgets()` et `strtol()` au lieu de `scanf()` ?

> La lecture d'une ligne complète avant sa conversion nous permet de mieux contrôler les saisies incorrectes et de détecter les caractères supplémentaires.

---

## Questions sur les graphes et les algorithmes

### 13. Qu'est-ce qu'un graphe ?

> Un graphe est une structure mathématique composée d'un ensemble de sommets et d'un ensemble d'arêtes représentant les relations entre ces sommets.

### 14. Pourquoi utiliser un graphe pondéré ?

> Parce que chaque connexion possède une valeur numérique représentant sa latence. Cette valeur constitue le poids de l'arête.

### 15. Pourquoi utiliser un graphe non orienté ?

> Parce que nous supposons que les connexions fonctionnent dans les deux sens avec la même latence.

### 16. Pourquoi avoir choisi une matrice d'adjacence ?

> Elle est simple à implémenter, permet un accès direct aux connexions en O(1) et reste adaptée à la petite taille de notre réseau.

### 17. Quel est l'inconvénient d'une matrice d'adjacence ?

> Elle nécessite un espace mémoire de O(V²), même lorsque le graphe contient peu de connexions.

### 18. Qu'est-ce que BFS ?

> BFS, ou parcours en largeur, est un algorithme qui explore les sommets d'un graphe niveau par niveau à l'aide d'une file.

### 19. Pourquoi BFS utilise-t-il une file ?

> Une file respecte le principe du premier entré, premier sorti, appelé FIFO. Elle permet donc d'explorer les sommets dans l'ordre de leur découverte.

### 20. Qu'est-ce que l'algorithme de Dijkstra ?

> C'est un algorithme permettant de déterminer les chemins de coût minimal depuis un sommet source dans un graphe dont les poids sont non négatifs.

### 21. Qu'est-ce que la relaxation ?

> La relaxation consiste à vérifier si un nouveau chemin permet d'atteindre un sommet avec un coût inférieur à celui précédemment connu. Si c'est le cas, nous mettons à jour sa distance et son prédécesseur.

### 22. Pourquoi implémenter BFS et Dijkstra ?

> BFS minimise le nombre d'arêtes traversées, tandis que Dijkstra minimise la somme de leurs poids. Nous souhaitions comparer ces deux critères d'optimisation.

### 23. BFS et Dijkstra donnent-ils toujours des résultats différents ?

> Non. Ils peuvent sélectionner le même chemin, notamment lorsqu'il n'existe qu'un seul chemin possible ou lorsque toutes les connexions ont le même poids.

### 24. Dijkstra fonctionne-t-il avec des poids négatifs ?

> Dijkstra ne garantit pas un résultat correct lorsque les arêtes possèdent des poids négatifs. Dans notre projet, les valeurs négatives représentent des câbles en panne et sont totalement ignorées par les algorithmes.

### 25. Pourquoi avoir choisi un million comme valeur de l'infini ?

> Notre réseau contient au maximum 20 appareils et chaque connexion possède une latence maximale de 999 millisecondes. Un chemin simple contient donc au maximum 19 connexions, soit un coût de 18 981 millisecondes. Un million est suffisamment supérieur à cette valeur.

### 26. Que se passe-t-il lorsqu'aucun chemin n'existe ?

> BFS termine son parcours sans découvrir la destination. Dans Dijkstra, la distance de la destination reste égale à l'infini. Les deux fonctions retournent alors un résultat indiquant l'absence de chemin disponible.

---

## Questions sur le diagnostic

### 27. Quelle est la différence entre un appareil hors ligne et un appareil inaccessible ?

> Un appareil hors ligne est désactivé. Un appareil inaccessible peut être opérationnel, mais aucun chemin disponible ne permet de l'atteindre depuis l'appareil de référence.

### 28. Quelle est la différence entre une panne d'appareil et une panne de câble ?

> Une panne d'appareil rend un sommet entier indisponible, tandis qu'une panne de câble rend indisponible une seule arête.

### 29. Comment calculez-vous le taux de connectivité ?

> Nous divisons le nombre d'appareils accessibles depuis l'appareil de référence par le nombre total de destinations possibles, puis nous multiplions le résultat par 100.

### 30. Pourquoi soustraire un au nombre total d'appareils ?

> Parce que l'appareil de référence est le point de départ du diagnostic et ne doit pas être compté parmi les destinations à atteindre.

### 31. Peut-on avoir une connectivité de 100 % malgré une panne ?

> Oui. Lorsqu'un chemin alternatif existe, tous les appareils peuvent rester accessibles malgré la panne d'un câble. Dans cette situation, notre application affiche un avertissement.

### 32. Comment améliorer la complexité du diagnostic ?

> Nous pourrions effectuer un seul parcours BFS à partir de l'appareil de référence et utiliser le tableau des sommets visités pour déterminer directement tous les appareils accessibles.

---

## Questions sur l'utilisation de l'intelligence artificielle

### 33. Avez-vous utilisé l'intelligence artificielle ?

> Oui, nous avons utilisé l'intelligence artificielle comme outil d'assistance pour la conception de l'architecture et la génération d'une première implémentation. Nous avons ensuite étudié le fonctionnement du programme, analysé les algorithmes et testé les différentes fonctionnalités.

Cette réponse doit correspondre au travail réellement effectué.

### 34. Êtes-vous capables de modifier le programme vous-mêmes ?

La meilleure réponse consiste à ouvrir le code et à effectuer une petite modification en expliquant son fonctionnement.

Exemples :

- Modifier la capacité maximale du réseau.
- Modifier une latence du réseau de démonstration.
- Ajouter un type d'appareil.
- Modifier les seuils de classification du diagnostic.
- Modifier un message affiché.

---

# 9. Fiche de révision rapide pour le jour de la soutenance

## Ordre exact de la démonstration

| Étape | Action | Saisie |
|---:|---|---|
| 1 | Charger le réseau de démonstration | `8` |
| 2 | Afficher le réseau | `4` |
| 3 | Comparer les algorithmes | `5 → 4 → 1 → 5` |
| 4 | Désactiver SwitchB | `7 → 1 → 3` |
| 5 | Exécuter Dijkstra | `5 → 3 → 1 → 5` |
| 6 | Désactiver SwitchA | `7 → 1 → 2` |
| 7 | Exécuter Dijkstra | `5 → 3 → 1 → 5` |
| 8 | Diagnostiquer le réseau | `6 → 1` |
| 9 | Restaurer le réseau | `7 → 5` |
| 10 | Relancer le diagnostic | `6 → 1` |
| 11 | Sauvegarder | `9` |

## Valeurs à mémoriser

```text
Nombre total d'appareils = 7

Router1  = ID 1
SwitchA  = ID 2
SwitchB  = ID 3
Server1  = ID 5

Latence BFS      = 90 ms
Latence Dijkstra = 20 ms

Gain de latence  = 70 ms
Reduction        = 77,78 %

Connectivité critique = 33,3 %
Connectivité restaurée = 100 %
```

## Définitions à retenir

```text
Appareil   = Sommet
Connexion  = Arete
Latence    = Poids

BFS        = Minimum de sauts
Dijkstra   = Minimum de poids total

File       = Premier entre, premier sorti

Matrice    = Tableau a deux dimensions

Panne d'appareil = Sommet indisponible
Panne de cable   = Arete indisponible
```

---

**Fin du guide de soutenance.**

---