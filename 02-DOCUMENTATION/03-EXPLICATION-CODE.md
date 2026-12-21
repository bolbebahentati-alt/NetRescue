# 📙 DOCUMENT 3 — `03-EXPLICATION-CODE.md`

# NetRescue Analyser — Explication du code source

> **Langage :** C99  
> **Niveau :** Débutant à intermédiaire  
> **Durée de lecture estimée :** 30 à 45 minutes  
> **Objectif :** Comprendre le fonctionnement interne du programme et préparer la défense du code.

---

# 1. Comment étudier le code source ?

Le nombre de lignes du programme peut sembler impressionnant au premier abord.

Cependant, l'application est composée de plusieurs petites fonctions ayant chacune une responsabilité précise.

Il n'est pas nécessaire de comprendre tout le programme simultanément.

### Ordre d'étude recommandé

```text
1. Les structures
        ↓
2. La fonction principale
        ↓
3. La gestion des appareils
        ↓
4. La matrice d'adjacence
        ↓
5. La gestion des connexions
        ↓
6. La simulation des pannes
        ↓
7. L'algorithme BFS
        ↓
8. L'algorithme de Dijkstra
        ↓
9. La reconstruction des chemins
        ↓
10. Le diagnostic
        ↓
11. La manipulation des fichiers
```

Il est conseillé de lire ce document en gardant le fichier `main.c` ou `main_fr.c` ouvert.

Utiliser `Ctrl + F` pour retrouver les fonctions mentionnées.

Pour chaque fonction importante, il faut être capable de répondre à quatre questions :

1. Quelles informations reçoit-elle ?
2. Quel traitement effectue-t-elle ?
3. Quel résultat retourne-t-elle ?
4. Pourquoi avons-nous besoin de cette fonction ?

---

# 2. Architecture générale du programme

Toute l'application repose sur une variable principale :

```c
Network network;
```

Cette variable représente l'ensemble du réseau virtuel.

```text
                         main()
                           |
                           v
                    Network network
                           |
         +-----------------+-----------------+
         |                 |                 |
         v                 v                 v
     Appareils         Connexions         Fichiers
         |                 |                 |
 Ajout/Suppression     Matrice         Sauvegarde
                           |            Chargement
                           v
                   Connexions actives
                           |
                   +-------+-------+
                   |               |
                   v               v
                  BFS           Dijkstra
                   |               |
                   +-------+-------+
                           |
                           v
                      PathResult
                           |
                           v
                  Affichage des résultats
```

### Exemple d'exécution

Lorsque l'utilisateur choisit Dijkstra, les fonctions suivantes sont appelées :

```text
main()
   ↓
pathMenu()
   ↓
selectPair()
   ↓
dijkstra()
   ↓
buildPath()
   ↓
displayPath()
```

Chaque fonction réalise une tâche précise.

---

# 3. Les bibliothèques utilisées

Au début du programme, nous incluons plusieurs bibliothèques standards du langage C.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <errno.h>
```

| Bibliothèque | Utilisation |
|---|---|
| `stdio.h` | Entrées, sorties et manipulation des fichiers |
| `stdlib.h` | Conversion numérique, valeur absolue et arrêt du programme |
| `string.h` | Manipulation des chaînes de caractères |
| `limits.h` | Limites des types numériques, non utilisée directement dans cette version |
| `ctype.h` | Vérification des caractères |
| `errno.h` | Détection des erreurs de conversion |

### Fonctions principales

| Fonction | Rôle |
|---|---|
| `printf()` | Afficher des informations |
| `fgets()` | Lire une ligne de caractères |
| `getchar()` | Lire un caractère |
| `strcpy()` | Copier une chaîne de caractères |
| `strcmp()` | Comparer deux chaînes |
| `strlen()` | Calculer la longueur d'une chaîne |
| `strtol()` | Convertir une chaîne en entier long |
| `abs()` | Obtenir la valeur absolue |
| `fopen()` | Ouvrir un fichier |
| `fclose()` | Fermer un fichier |
| `fprintf()` | Écrire dans un fichier |
| `fscanf()` | Lire des informations depuis un fichier |

---

# 4. Les constantes

```c
#define MAX_DEVICES 20
#define MAX_NAME 30
#define MAX_LATENCY 999
#define INF 1000000
#define SAVE_FILE "network.txt"
```

| Constante | Signification |
|---|---|
| `MAX_DEVICES` | Nombre maximal d'appareils |
| `MAX_NAME` | Taille maximale de stockage d'un nom |
| `MAX_LATENCY` | Latence maximale autorisée |
| `INF` | Représentation de l'infini |
| `SAVE_FILE` | Nom du fichier de sauvegarde |

## Pourquoi utiliser des constantes ?

Au lieu d'écrire :

```c
int matrix[20][20];
```

Nous écrivons :

```c
int matrix[MAX_DEVICES][MAX_DEVICES];
```

Cela simplifie la modification et la maintenance du programme.

Pour augmenter la capacité maximale, nous pouvons modifier la constante plutôt que rechercher toutes les occurrences du nombre 20.

## Pourquoi un nom contient-il au maximum 29 caractères ?

```c
char name[30];
```

En langage C, une chaîne de caractères doit se terminer par le caractère nul :

```c
'\0'
```

Nous disposons donc de :

```text
29 caractères utilisables
+
1 caractère de terminaison
=
30 positions
```

---

# 5. Les structures de données

L'application utilise trois structures principales :

```text
Device
Network
PathResult
```

Elles constituent la base du projet.

---

## 5.1. Structure Device

```c
typedef struct
{
    char name[MAX_NAME];
    int type;
    int online;

} Device;
```

Cette structure représente un appareil individuel.

### Exemple

```c
Device router;

strcpy(router.name, "Router1");

router.type = 1;

router.online = 1;
```

La variable contient maintenant :

```text
Device
+---------------------+
| name   : Router1    |
| type   : 1          |
| online : 1          |
+---------------------+
```

### Signification des types

| Valeur | Type |
|---:|---|
| 1 | Routeur |
| 2 | Commutateur |
| 3 | Ordinateur |
| 4 | Serveur |
| 5 | Imprimante |

### État de fonctionnement

| Valeur | Signification |
|---:|---|
| 1 | En ligne |
| 0 | Hors ligne |

### Pourquoi utiliser `typedef` ?

Le mot-clé `typedef` permet de définir un nouveau nom de type.

Nous pouvons ainsi déclarer directement :

```c
Device router;
```

Cela rend les déclarations plus simples et plus lisibles.

---

## 5.2. Structure Network

```c
typedef struct
{
    char name[MAX_NAME];

    Device devices[MAX_DEVICES];

    int matrix[MAX_DEVICES][MAX_DEVICES];

    int count;

} Network;
```

Cette structure représente l'ensemble du réseau.

Elle contient :

1. Le nom du réseau.
2. Un tableau d'appareils.
3. Une matrice d'adjacence.
4. Le nombre actuel d'appareils.

### Représentation visuelle

```text
Network
│
├── name
│   └── "MyNetwork"
│
├── count
│   └── 5
│
├── devices[20]
│   ├── [0] Router1
│   ├── [1] Switch1
│   ├── [2] PC1
│   ├── [3] PC2
│   ├── [4] Server1
│   └── Positions restantes inutilisees
│
└── matrix[20][20]
    └── Informations des connexions
```

### Accéder au premier appareil

```c
network.devices[0]
```

### Accéder au nom du premier appareil

```c
network.devices[0].name
```

### Accéder à son état

```c
network.devices[0].online
```

### Accéder à une connexion

```c
network.matrix[0][1]
```

Cette instruction représente la connexion entre le premier et le deuxième appareil.

### Différence entre identifiant et indice

Les tableaux en C commencent à l'indice zéro.

Les identifiants affichés commencent à un.

| ID affiché | Indice dans le tableau |
|---:|---:|
| 1 | 0 |
| 2 | 1 |
| 3 | 2 |
| 4 | 3 |
| 5 | 4 |

Lors de la lecture d'un identifiant :

```c
id = readInt("ID : ", 1, net->count) - 1;
```

Lors de son affichage :

```c
printf("%d", i + 1);
```

---

## 5.3. Structure PathResult

```c
typedef struct
{
    int path[MAX_DEVICES];
    int length;
    int latency;
    int found;

} PathResult;
```

Cette structure contient le résultat d'un algorithme de recherche de chemin.

| Membre | Signification |
|---|---|
| `path[]` | Indices des appareils appartenant au chemin |
| `length` | Nombre d'appareils dans le chemin |
| `latency` | Latence totale |
| `found` | Indique si un chemin a été trouvé |

### Exemple

Considérons le chemin suivant :

```text
Router1 → SwitchB → SwitchC → Server1
```

Ses indices internes sont :

```text
Router1 = 0
SwitchB = 2
SwitchC = 3
Server1 = 4
```

La structure contient donc :

```text
PathResult
+--------------------------+
| path    : [0, 2, 3, 4]   |
| length  : 4              |
| latency : 20             |
| found   : 1              |
+--------------------------+
```

### Pourquoi le nombre de sauts est-il égal à `length - 1` ?

```text
A ------ B ------ C ------ D
```

Nous avons quatre appareils, mais seulement trois connexions.

```c
int hops = result.length - 1;
```

### Pourquoi créer cette structure ?

Une fonction C ne peut pas retourner directement un tableau ordinaire par valeur.

Cependant, elle peut retourner une structure contenant un tableau.

Cela permet à BFS et Dijkstra de retourner plusieurs informations dans un seul résultat.

---

# 6. Comprendre les pointeurs

De nombreuses fonctions reçoivent un pointeur vers la structure Network.

Exemple :

```c
void addDevice(Network *net)
```

Cette fonction est appelée de la manière suivante :

```c
addDevice(&network);
```

## 6.1. Que signifie `&` ?

L'opérateur `&` permet d'obtenir l'adresse mémoire d'une variable.

```c
&network
```

Signifie :

> Donner l'adresse mémoire de la variable network.

## 6.2. Que signifie `*` dans une déclaration ?

```c
Network *net;
```

Déclare un pointeur capable de contenir l'adresse d'une structure Network.

```text
main()
+-------------------------+
| Network network         |
|                         |
| count = 5               |
| devices[...]            |
| matrix[...]             |
+-------------------------+
             ^
             |
             |
+-------------------------+
| Network *net            |
| Adresse de network      |
+-------------------------+
addDevice()
```

Les deux fonctions travaillent ainsi sur la même structure.

---

## 6.3. Pourquoi utiliser un pointeur ?

Considérons :

```c
void reset(Network net)
{
    net.count = 0;
}
```

Cette fonction reçoit une copie de la structure.

Modifier cette copie ne modifie pas le réseau original.

Considérons maintenant :

```c
void reset(Network *net)
{
    net->count = 0;
}
```

Lorsqu'elle est appelée avec :

```c
reset(&network);
```

La structure originale est directement modifiée.

### Avantages

- Modifier la structure originale.
- Éviter la copie complète du réseau.
- Réduire les traitements inutiles.

---

## 6.4. L'opérateur flèche

Les expressions suivantes sont équivalentes :

```c
net->count
```

```c
(*net).count
```

L'opérateur `->` facilite l'accès aux membres d'une structure à travers un pointeur.

| Type de variable | Syntaxe |
|---|---|
| `Network network` | `network.count` |
| `Network *net` | `net->count` |

---

## 6.5. Le mot-clé `const`

Certaines fonctions reçoivent :

```c
const Network *net
```

Par exemple :

```c
void displayDevices(const Network *net)
```

Le mot-clé `const` indique que la fonction ne doit pas modifier le réseau à travers ce pointeur.

Elle peut lire :

```c
printf("%d", net->count);
```

Mais elle ne peut pas modifier :

```c
net->count++;
```

### Fonctions modifiant le réseau

- `addDevice()`
- `removeDevice()`
- `setConnection()`
- `restoreNetwork()`

### Fonctions consultant uniquement le réseau

- `displayDevices()`
- `displayNetwork()`
- `bfs()`
- `dijkstra()`
- `saveNetwork()`

---

# 7. La fonction principale `main()`

Voici une représentation simplifiée :

```c
int main(void)
{
    Network network;

    int choice;

    initializeNetwork(&network);

    do
    {
        choice = readInt("Votre choix : ", 0, 10);

        switch (choice)
        {
            /* Execution de l'option choisie */
        }

    } while (choice != 0);

    return 0;
}
```

## Étape 1 — Déclaration du réseau

```c
Network network;
```

Cette variable contient l'ensemble des informations du réseau.

## Étape 2 — Déclaration du choix

```c
int choice;
```

Cette variable contient l'option sélectionnée par l'utilisateur.

## Étape 3 — Initialisation

```c
initializeNetwork(&network);
```

Prépare un réseau vide.

## Étape 4 — Répétition du menu

```c
do
{
    /* Menu */
}
while (choice != 0);
```

Une boucle `do while` s'exécute au moins une fois.

Elle convient donc parfaitement à un menu interactif.

## Étape 5 — Exécution du choix

```c
switch (choice)
{
    case 1:
        createNetwork(&network);
        break;

    case 2:
        deviceMenu(&network);
        break;
}
```

L'instruction `switch` dirige l'exécution vers la fonction correspondant au choix de l'utilisateur.

## Étape 6 — Fin du programme

Lorsque l'utilisateur saisit zéro, la condition devient fausse et la boucle se termine.

```c
return 0;
```

Indique que le programme s'est terminé normalement.

---

# 8. Initialisation du réseau

```c
void initializeNetwork(Network *net)
{
    *net = (Network){0};

    strcpy(net->name, "NewNetwork");
}
```

L'instruction suivante peut sembler compliquée :

```c
*net = (Network){0};
```

Elle crée une structure Network initialisée à zéro et l'affecte à la structure originale.

Cela signifie :

```text
count = 0

Toutes les valeurs de la matrice = 0

Tous les champs numeriques = 0

Toutes les chaines sont initialement vides
```

Ensuite :

```c
strcpy(net->name, "NewNetwork");
```

Attribue un nom par défaut au réseau.

### Pourquoi initialiser les données ?

Les variables locales non initialisées peuvent contenir des valeurs indéterminées.

Sans initialisation, la matrice pourrait contenir des valeurs inattendues.

L'initialisation garantit un état de départ connu.

---

# 9. Validation des saisies

Trois fonctions assurent principalement la validation :

```c
readLine()
readInt()
readName()
```

## 9.1. Lecture d'une ligne

```c
fgets(buffer, size, stdin);
```

Lit une ligne saisie par l'utilisateur en respectant la capacité du tableau.

Pour supprimer le retour à la ligne :

```c
buffer[strcspn(buffer, "\n")] = '\0';
```

`strcspn()` recherche la position du retour à la ligne ou la fin de la chaîne.

Avant :

```text
R o u t e r 1 \n \0
```

Après :

```text
R o u t e r 1 \0
```

## 9.2. Lecture d'un entier

```c
value = strtol(buffer, &end, 10);
```

Cette fonction convertit une chaîne en entier long.

Exemple :

```text
Saisie : "125"

Resultat : 125
```

Le nombre `10` indique une conversion en base décimale.

Le pointeur `end` permet de connaître l'endroit où la conversion s'est arrêtée.

### Exemple incorrect

```text
Saisie : "12abc"

value = 12

end pointe vers "abc"
```

L'application détecte les caractères supplémentaires et refuse la saisie.

Elle vérifie également que la valeur respecte les limites autorisées.

```c
value >= min && value <= max
```

## 9.3. Lecture des noms

La fonction `readName()` accepte uniquement :

- Les lettres.
- Les chiffres.
- Les tirets.
- Les tirets bas.

Exemples valides :

```text
Router1
Switch_A
Ordinateur-01
UniversityLab
```

Les espaces sont interdits afin de simplifier la lecture du fichier de sauvegarde.

---

# 10. Gestion des appareils

## 10.1. Ajouter un appareil

Le principe de la fonction `addDevice()` est le suivant :

```c
Device device;

device.type = readInt("Type : ", 1, 5);

readName("Nom : ", device.name);

device.online = 1;

net->devices[net->count] = device;

net->count++;
```

La fonction complète vérifie également la capacité maximale et l'existence d'un appareil portant le même nom.

### Exemple

Initialement :

```text
count = 2

Indice 0 → Router1
Indice 1 → Switch1
Indice 2 → Vide
```

Nous ajoutons PC1.

```c
net->devices[net->count] = device;
```

Puisque `count` vaut 2 :

```c
net->devices[2] = device;
```

Ensuite :

```c
net->count++;
```

Résultat :

```text
count = 3

Indice 0 → Router1
Indice 1 → Switch1
Indice 2 → PC1
```

Le nombre actuel d'appareils correspond donc à l'indice de la prochaine position disponible.

---

## 10.2. Vérifier l'existence d'un nom

```c
if (strcmp(net->devices[i].name, name) == 0)
```

La fonction `strcmp()` compare deux chaînes de caractères.

Elle retourne zéro lorsqu'elles sont identiques.

```c
strcmp("Router1", "Router1")
```

Retourne :

```text
0
```

Cette vérification empêche l'ajout de deux appareils ayant exactement le même nom.

---

## 10.3. Supprimer un appareil

La suppression d'un appareil nécessite la modification :

- Du tableau d'appareils.
- De la matrice d'adjacence.

Considérons :

```text
Indice 0 → A
Indice 1 → B
Indice 2 → C
Indice 3 → D
```

Nous souhaitons supprimer B.

```c
for (i = id; i < oldCount - 1; i++)
{
    net->devices[i] = net->devices[i + 1];
}
```

### Avant

```text
[A] [B] [C] [D]
```

### Après

```text
[A] [C] [D]
```

Il faut également supprimer la ligne et la colonne correspondant à B dans la matrice.

### Matrice originale

```text
      A   B   C   D

A     0   5   0   7
B     5   0   3   0
C     0   3   0   8
D     7   0   8   0
```

### Après suppression de B

```text
      A   C   D

A     0   0   7
C     0   0   8
D     7   8   0
```

Les lignes et colonnes sont décalées à l'aide de boucles imbriquées.

La dernière ligne et la dernière colonne inutilisées sont ensuite remises à zéro afin d'éviter que d'anciennes connexions réapparaissent lors de l'ajout d'un nouvel appareil.

---

# 11. La matrice d'adjacence

La matrice d'adjacence est la structure de données centrale de notre projet.

```c
int matrix[MAX_DEVICES][MAX_DEVICES];
```

Chaque ligne et chaque colonne correspondent à un appareil.

Considérons :

```text
A ------5ms------ B ------10ms------ C
```

La matrice correspondante est :

```text
      A    B    C

A     0    5    0
B     5    0   10
C     0   10    0
```

En langage C :

```c
matrix[0][1] = 5;
matrix[1][0] = 5;

matrix[1][2] = 10;
matrix[2][1] = 10;
```

### Pourquoi la diagonale contient-elle uniquement des zéros ?

Une case située sur la diagonale représente une connexion d'un appareil vers lui-même.

Exemple :

```c
matrix[0][0]
```

Représente une connexion de A vers A.

Notre application interdit ce type de connexion.

### Signification des valeurs

| Valeur | Signification |
|---:|---|
| `0` | Aucune connexion |
| `10` | Connexion active avec une latence de 10 ms |
| `-10` | Câble en panne dont la latence originale est de 10 ms |

---

# 12. Gestion des connexions

## 12.1. Créer une connexion

```c
void setConnection(Network *net,
                   int a,
                   int b,
                   int weight)
{
    net->matrix[a][b] = weight;

    net->matrix[b][a] = weight;
}
```

Supposons :

```c
setConnection(net, 0, 1, 10);
```

La matrice devient :

```text
      A    B

A     0   10
B    10    0
```

Les deux positions sont modifiées car notre graphe est non orienté.

Cette opération possède une complexité de O(1).

## 12.2. Supprimer une connexion

```c
setConnection(net, a, b, 0);
```

La connexion est définitivement supprimée.

## 12.3. Modifier une connexion

```c
setConnection(net, a, b, 25);
```

L'ancienne latence est remplacée par la nouvelle.

## 12.4. Éviter d'afficher deux fois une connexion

```c
for (i = 0; i < net->count; i++)
{
    for (j = i + 1; j < net->count; j++)
    {
        /* Affichage */
    }
}
```

Pourquoi `j` commence-t-il à `i + 1` ?

Parce que la matrice est symétrique.

```text
      A   B   C

A     0   5   7
B     5   0   3
C     7   3   0
```

La connexion A-B apparaît deux fois.

Nous parcourons uniquement la partie triangulaire supérieure.

```text
      A   B   C

A     -   5   7
B     -   -   3
C     -   -   -
```

Ainsi, chaque connexion est affichée une seule fois.

---

# 13. Simulation des pannes

## 13.1. Panne d'appareil

Pour désactiver un appareil :

```c
net->devices[id].online = 0;
```

Pour le réactiver :

```c
net->devices[id].online = 1;
```

L'appareil n'est pas supprimé du tableau.

Ses connexions restent enregistrées dans la matrice.

## 13.2. Panne de câble

```c
setConnection(net, a, b, -abs(weight));
```

Exemple :

```text
Latence originale : 10

Apres la panne : -10
```

Pour restaurer le câble :

```c
setConnection(net, a, b, abs(weight));
```

Résultat :

```text
10
```

La fonction `abs()` retourne la valeur absolue d'un entier.

```text
abs(10)  = 10

abs(-10) = 10
```

## 13.3. Vérification de la disponibilité d'une connexion

L'une des fonctions les plus importantes du programme est :

```c
int isAvailable(const Network *net,
                int a,
                int b)
{
    return net->devices[a].online &&
           net->devices[b].online &&
           net->matrix[a][b] > 0;
}
```

Elle vérifie trois conditions :

1. Le premier appareil est-il en ligne ?
2. Le deuxième appareil est-il en ligne ?
3. La connexion est-elle active ?

L'opérateur logique `&&` exige que les trois conditions soient vraies.

| Appareil A | Appareil B | Valeur de la matrice | Disponible ? |
|---|---|---:|---|
| En ligne | En ligne | 10 | Oui |
| En ligne | En ligne | 0 | Non |
| En ligne | En ligne | -10 | Non |
| Hors ligne | En ligne | 10 | Non |
| En ligne | Hors ligne | 10 | Non |

BFS et Dijkstra utilisent tous les deux cette fonction.

Il n'est donc pas nécessaire de réécrire les algorithmes pour gérer les différentes pannes.

---

# 14. L'algorithme BFS — Parcours en largeur

## 14.1. Définition

BFS signifie **Breadth-First Search**, traduit en français par **parcours en largeur**.

Cet algorithme explore les sommets d'un graphe niveau par niveau.

Considérons :

```text
                 A
               /   \
              B     C
             / \     \
            D   E     F
```

En commençant par A :

```text
Niveau 0 : A

Niveau 1 : B, C

Niveau 2 : D, E, F
```

BFS explore tous les sommets situés à une distance d'une arête avant d'explorer ceux situés à deux arêtes.

Cette propriété lui permet de trouver un chemin contenant un nombre minimal d'arêtes.

---

## 14.2. Pourquoi utiliser une file ?

Une file respecte le principe :

```text
FIFO = First In, First Out

Premier entré, premier sorti
```

Imaginons une file d'attente.

La première personne arrivée est la première personne servie.

```text
Sortie                       Entree
   ←     [A] [B] [C] [D]       ←
```

BFS utilise une file afin de conserver l'ordre de découverte des sommets.

---

## 14.3. Les variables utilisées

```c
int visited[MAX_DEVICES] = {0};

int previous[MAX_DEVICES];

int queue[MAX_DEVICES];

int front = 0;

int rear = 0;
```

| Variable | Rôle |
|---|---|
| `visited[]` | Mémoriser les sommets déjà découverts |
| `previous[]` | Mémoriser le prédécesseur de chaque sommet |
| `queue[]` | Stocker les sommets en attente d'exploration |
| `front` | Indice du prochain élément à retirer |
| `rear` | Indice de la prochaine insertion |
| `current` | Sommet actuellement exploré |

---

## 14.4. Étape 1 — Initialisation

```c
for (i = 0; i < net->count; i++)
{
    previous[i] = -1;
}
```

Initialement, aucun sommet ne possède de prédécesseur.

Nous utilisons `-1`, car les indices valides commencent à zéro.

```text
previous = [-1, -1, -1, -1, -1]

visited  = [0, 0, 0, 0, 0]
```

## 14.5. Étape 2 — Insérer le sommet source

```c
queue[rear] = source;

rear++;

visited[source] = 1;
```

Si le sommet source est A :

```text
File = [A]

front = 0

rear = 1

visited = [1, 0, 0, 0, 0]
```

## 14.6. Étape 3 — Vérifier que la file n'est pas vide

```c
while (front < rear)
```

Lorsque :

```text
front = rear
```

La file est vide.

Lorsque :

```text
front < rear
```

Il reste au moins un sommet à explorer.

## 14.7. Étape 4 — Retirer le premier sommet

```c
current = queue[front];

front++;
```

Le premier sommet est retiré logiquement en avançant l'indice `front`.

Nous n'avons pas besoin de décaler les éléments du tableau.

## 14.8. Étape 5 — Explorer les voisins

```c
for (i = 0; i < net->count; i++)
{
    if (isAvailable(net, current, i)
        && !visited[i])
    {
        visited[i] = 1;

        previous[i] = current;

        queue[rear] = i;

        rear++;
    }
}
```

Pour chaque voisin potentiel, l'algorithme vérifie :

- Si la connexion est disponible.
- Si le sommet n'a pas encore été découvert.

Si les conditions sont satisfaites :

1. Le sommet est marqué comme découvert.
2. Son prédécesseur est enregistré.
3. Il est ajouté à la file.

### Pourquoi marquer immédiatement le sommet ?

Pour éviter que plusieurs sommets ajoutent le même voisin dans la file.

Chaque sommet est ainsi inséré au maximum une fois.

---

## 14.9. Exemple complet d'exécution

Considérons :

```text
             A
            / \
           B   C
           |   |
           E---D
```

Nous recherchons un chemin de A vers E.

| Étape | Sommet exploré | Contenu restant de la file | Nouveaux sommets |
|---:|---|---|---|
| 1 | — | A | A |
| 2 | A | B, C | B, C |
| 3 | B | C, E | E |
| 4 | C | E, D | D |
| 5 | E | D | Destination atteinte |

Les prédécesseurs sont :

```text
previous[B] = A

previous[C] = A

previous[E] = B

previous[D] = C
```

Pour retrouver le chemin :

```text
E ← B ← A
```

Nous inversons l'ordre :

```text
A → B → E
```

Le chemin contient deux arêtes.

## 14.10. Pseudo-code de BFS

```text
DEBUT

Créer une file vide.

Marquer tous les sommets comme non visités.

Ajouter le sommet source dans la file.

Marquer le sommet source comme visité.

TANT QUE la file n'est pas vide :

    Retirer le premier sommet.

    SI le sommet est la destination :
        Arrêter.

    POUR chaque voisin :

        SI la connexion est disponible
        ET le voisin n'est pas visité :

            Marquer le voisin comme visité.

            Enregistrer son prédécesseur.

            Ajouter le voisin dans la file.

SI la destination a été découverte :

    Reconstruire et retourner le chemin.

SINON :

    Retourner un échec.

FIN
```

### Complexité

Avec notre matrice d'adjacence, chaque sommet exploré nécessite potentiellement le parcours d'une ligne entière.

```text
V sommets × V voisins potentiels

Complexité temporelle : O(V²)

Espace auxiliaire : O(V)
```

---

# 15. L'algorithme de Dijkstra

## 15.1. Définition

L'algorithme de Dijkstra permet de trouver un chemin de coût minimal dans un graphe dont les poids des arêtes sont non négatifs.

Dans notre application :

```text
Poids = Latence simulée
```

Dijkstra recherche donc le chemin possédant la latence totale minimale.

Contrairement à BFS, il prend en considération les valeurs numériques associées aux connexions.

---

## 15.2. Principe général

Imaginons que nous souhaitons rejoindre un appareil B depuis un appareil A.

Au départ, nous savons uniquement que la distance entre A et lui-même est nulle.

Toutes les autres distances sont inconnues.

Progressivement, nous découvrons différents chemins.

Chaque fois qu'un chemin moins coûteux est découvert, nous mettons à jour les informations enregistrées.

L'algorithme sélectionne régulièrement le sommet non visité possédant la plus petite distance connue.

---

## 15.3. Variables utilisées

```c
int distance[MAX_DEVICES];

int visited[MAX_DEVICES] = {0};

int previous[MAX_DEVICES];
```

| Tableau | Rôle |
|---|---|
| `distance[]` | Plus petite distance actuellement connue depuis la source |
| `visited[]` | Indique si la distance minimale a été définitivement déterminée |
| `previous[]` | Prédécesseur du sommet dans le chemin sélectionné |

Variables supplémentaires :

```c
int current;

int minimum;

int newDistance;
```

| Variable | Signification |
|---|---|
| `current` | Sommet sélectionné pour l'exploration |
| `minimum` | Plus petite distance trouvée pendant la sélection |
| `newDistance` | Coût d'un nouveau chemin potentiel |

---

## 15.4. Étape 1 — Initialisation

```c
for (i = 0; i < net->count; i++)
{
    distance[i] = INF;

    previous[i] = -1;
}
```

Toutes les distances sont initialement considérées comme infinies.

La distance du sommet source est mise à zéro.

```c
distance[source] = 0;
```

Exemple :

```text
Sommet :       A     B     C     D

Distance :     0     ∞     ∞     ∞

Visite :       0     0     0     0

Precedent :   -1    -1    -1    -1
```

### Pourquoi utiliser l'infini ?

Parce que nous n'avons pas encore découvert de chemin permettant d'atteindre les autres sommets.

Dans le programme :

```c
#define INF 1000000
```

Le coût maximal d'un chemin simple est :

```text
19 × 999 = 18 981
```

La valeur d'un million est donc suffisamment grande pour représenter une distance inconnue.

---

## 15.5. Étape 2 — Rechercher le sommet le plus proche

```c
minimum = INF;

current = -1;

for (j = 0; j < net->count; j++)
{
    if (!visited[j] &&
        distance[j] < minimum)
    {
        minimum = distance[j];

        current = j;
    }
}
```

Cette boucle recherche un sommet satisfaisant deux conditions :

- Il n'a pas encore été définitivement traité.
- Sa distance connue est la plus petite parmi les sommets restants.

Exemple :

```text
Sommet :      A     B     C     D

Distance :    0    10     2     ∞

Visite :      1     0     0     0
```

L'algorithme sélectionne C.

Pourquoi ?

- A est déjà visité.
- La distance de B est 10.
- La distance de C est 2.
- D est encore considéré comme inaccessible.

---

## 15.6. Étape 3 — Vérifier la possibilité de continuer

```c
if (current == -1)
    break;
```

Si aucun sommet accessible non visité n'existe, l'algorithme s'arrête.

Sinon :

```c
visited[current] = 1;
```

La distance minimale du sommet sélectionné est désormais définitive.

---

## 15.7. Étape 4 — Relaxation des arêtes

Il s'agit de l'étape la plus importante de Dijkstra.

```c
newDistance = distance[current]
            + net->matrix[current][j];
```

Cette instruction calcule le coût permettant d'atteindre un voisin en passant par le sommet actuel.

Considérons :

```text
A ----5ms---- B ----3ms---- C
```

Si nous savons que :

```text
distance[B] = 5
```

Alors :

```text
newDistance = 5 + 3

newDistance = 8
```

Nous pouvons atteindre C en passant par B pour un coût total de 8.

Nous comparons ensuite ce résultat avec la distance précédemment connue.

```c
if (newDistance < distance[j])
{
    distance[j] = newDistance;

    previous[j] = current;
}
```

Si le nouveau chemin est moins coûteux, nous mettons à jour la distance et le prédécesseur.

Cette opération est appelée **relaxation**.

---

## 15.8. Exemple complet d'exécution de Dijkstra

Considérons le graphe suivant :

```text
              10
        A ---------- B
        |            |
      2 |            | 1
        |            |
        C ---------- D
               3
```

Nous souhaitons rejoindre B depuis A.

Deux chemins sont possibles.

```text
A → B

Coût = 10
```

```text
A → C → D → B

Coût = 2 + 3 + 1 = 6
```

Dijkstra doit sélectionner le deuxième chemin.

### État initial

| Sommet | Distance | Visité | Prédécesseur |
|---|---:|---|---|
| A | 0 | Non | — |
| B | ∞ | Non | — |
| C | ∞ | Non | — |
| D | ∞ | Non | — |

### Itération 1 — Sélection de A

Le sommet le plus proche est A.

Ses voisins sont B et C.

```text
A → B = 10

A → C = 2
```

Mise à jour :

| Sommet | Distance | Visité | Prédécesseur |
|---|---:|---|---|
| A | 0 | Oui | — |
| B | 10 | Non | A |
| C | 2 | Non | A |
| D | ∞ | Non | — |

### Itération 2 — Sélection de C

C possède la plus petite distance parmi les sommets non visités.

```text
distance[C] = 2
```

C est connecté à D avec un coût de 3.

```text
Nouvelle distance vers D = 2 + 3

Nouvelle distance vers D = 5
```

| Sommet | Distance | Visité | Prédécesseur |
|---|---:|---|---|
| A | 0 | Oui | — |
| B | 10 | Non | A |
| C | 2 | Oui | A |
| D | 5 | Non | C |

### Itération 3 — Sélection de D

D possède maintenant la distance minimale restante.

```text
distance[D] = 5
```

D est connecté à B avec un coût de 1.

```text
Nouvelle distance vers B = 5 + 1

Nouvelle distance vers B = 6
```

Ancienne distance :

```text
distance[B] = 10
```

Puisque :

```text
6 < 10
```

Nous effectuons une relaxation.

| Sommet | Distance | Visité | Prédécesseur |
|---|---:|---|---|
| A | 0 | Oui | — |
| B | **6** | Non | **D** |
| C | 2 | Oui | A |
| D | 5 | Oui | C |

### Itération 4 — Sélection de B

B est notre destination.

Sa distance minimale est maintenant définitive.

| Sommet | Distance | Visité | Prédécesseur |
|---|---:|---|---|
| A | 0 | Oui | — |
| B | 6 | Oui | D |
| C | 2 | Oui | A |
| D | 5 | Oui | C |

L'algorithme s'arrête.

Résultat :

```text
A → C → D → B

Coût total = 6
```

---

## 15.9. Pseudo-code de Dijkstra

```text
DEBUT

Initialiser toutes les distances à l'infini.

Initialiser la distance de la source à zéro.

Marquer tous les sommets comme non visités.

REPETER :

    Rechercher le sommet non visité
    possédant la plus petite distance connue.

    SI aucun sommet accessible n'existe :
        Arrêter.

    Marquer le sommet sélectionné comme visité.

    SI le sommet est la destination :
        Arrêter.

    POUR chaque voisin disponible :

        Calculer la nouvelle distance possible.

        SI la nouvelle distance est plus petite :

            Mettre à jour la distance.

            Mettre à jour le prédécesseur.

SI la distance de destination reste infinie :

    Retourner un échec.

SINON :

    Reconstruire le chemin.

FIN
```

## 15.10. Complexité

Pour chaque sommet, l'algorithme effectue notamment :

- Une recherche linéaire du sommet de distance minimale.
- Un parcours de la ligne correspondante de la matrice d'adjacence.

```text
Complexité temporelle : O(V²)

Espace auxiliaire : O(V)
```

---

# 16. Reconstruction du chemin

BFS et Dijkstra utilisent une fonction commune :

```c
buildPath()
```

Cette fonction reconstruit le chemin à partir du tableau des prédécesseurs.

Considérons :

```text
A → C → D → B
```

Pendant l'exécution, l'algorithme enregistre :

```text
previous[C] = A

previous[D] = C

previous[B] = D
```

Nous commençons par la destination B.

```text
Prédécesseur de B = D

Prédécesseur de D = C

Prédécesseur de C = A
```

Nous obtenons le chemin dans l'ordre inverse :

```text
B → D → C → A
```

## 16.1. Stockage du chemin inversé

```c
while (current != -1 && count < MAX_DEVICES)
{
    reverse[count] = current;

    count++;

    if (current == source)
        break;

    current = previous[current];
}
```

Le tableau temporaire contient :

```text
reverse = [B, D, C, A]
```

## 16.2. Inversion du tableau

```c
for (i = 0; i < count; i++)
{
    result.path[i] = reverse[count - 1 - i];
}
```

| `i` | `count - 1 - i` | Sommet récupéré |
|---:|---:|---|
| 0 | 3 | A |
| 1 | 2 | C |
| 2 | 1 | D |
| 3 | 0 | B |

Le résultat devient :

```text
result.path = [A, C, D, B]
```

## 16.3. Calcul de la latence totale

```c
for (i = 0; i < count - 1; i++)
{
    a = result.path[i];

    b = result.path[i + 1];

    result.latency += net->matrix[a][b];
}
```

Pour notre exemple :

```text
A → C = 2

C → D = 3

D → B = 1
```

La latence totale est :

```text
2 + 3 + 1 = 6
```

La fonction retourne ensuite une structure `PathResult` complète.

---

# 17. Comparaison des algorithmes

La fonction :

```c
compareAlgorithms()
```

Exécute les deux algorithmes avec les mêmes sommets de départ et d'arrivée.

```c
resultBFS = bfs(net, source, destination);

resultDijkstra = dijkstra(net, source, destination);
```

Les deux fonctions retournent une structure `PathResult`.

Nous pouvons donc comparer facilement :

- Les chemins obtenus.
- Le nombre de sauts.
- La latence totale.

## Calcul de la différence

```c
difference = resultBFS.latency
           - resultDijkstra.latency;
```

Exemple :

```text
difference = 90 - 20

difference = 70 ms
```

## Calcul du pourcentage de réduction

```c
percentage = difference * 100.0
           / resultBFS.latency;
```

Exemple :

```text
percentage = 70 × 100 / 90

percentage = 77,78 %
```

### Pourquoi utiliser `100.0` plutôt que `100` ?

Parce que `100.0` est une valeur à virgule flottante.

Elle permet d'éviter une division entière qui supprimerait la partie décimale.

```c
70 * 100 / 90
```

Donne :

```text
77
```

Alors que :

```c
70 * 100.0 / 90
```

Donne approximativement :

```text
77,777778
```

---

# 18. Diagnostic du réseau

La fonction :

```c
diagnoseNetwork()
```

Évalue la connectivité à partir d'un appareil de référence.

## 18.1. Variables principales

```c
int online = 0;

int broken = 0;

int reachable = 0;

int reference;

double health;
```

| Variable | Signification |
|---|---|
| `online` | Nombre d'appareils opérationnels |
| `broken` | Nombre de câbles en panne |
| `reachable` | Nombre de destinations accessibles |
| `reference` | Indice de l'appareil de référence |
| `health` | Taux de connectivité |

## 18.2. Compter les appareils opérationnels

```c
if (net->devices[i].online)
    online++;
```

Le compteur augmente à chaque appareil opérationnel rencontré.

Le nombre d'appareils hors ligne est obtenu grâce à :

```c
net->count - online
```

## 18.3. Déterminer les appareils accessibles

Pour chaque autre appareil en ligne, nous exécutons BFS :

```c
result = bfs(net, reference, i);
```

Si un chemin est trouvé :

```c
if (result.found)
{
    reachable++;
}
```

## 18.4. Compter les câbles en panne

```c
if (net->matrix[i][j] < 0)
{
    broken++;
}
```

Nous parcourons uniquement la partie supérieure de la matrice pour éviter de compter deux fois la même panne.

## 18.5. Calculer le taux de connectivité

```c
health = reachable * 100.0 / (net->count - 1);
```

Exemples :

| Total d'appareils | Appareils accessibles | Connectivité |
|---:|---:|---:|
| 5 | 4 | 100 % |
| 5 | 3 | 75 % |
| 7 | 2 | 33,33 % |

La fonction exige au minimum deux appareils afin d'éviter une division par zéro.

## 18.6. Afficher la barre de progression

```c
int filled = (int)(percentage / 5);
```

La barre contient 20 positions.

Chaque position représente 5 %.

```text
100 / 20 = 5
```

Pour 75 % :

```text
75 / 5 = 15
```

Nous affichons donc 15 positions remplies.

```text
[###############-----] 75%
```

Le code correspondant est :

```c
for (i = 0; i < 20; i++)
{
    if (i < filled)
        printf("#");

    else
        printf("-");
}
```

---

# 19. Manipulation des fichiers

L'application sauvegarde les informations dans un fichier texte nommé :

```text
network.txt
```

## 19.1. Sauvegarde

```c
FILE *file;

file = fopen(SAVE_FILE, "w");
```

Le mode `"w"` signifie écriture.

Si le fichier existe, son contenu précédent est remplacé.

Sinon, un nouveau fichier est créé.

### Vérification de l'ouverture

```c
if (file == NULL)
{
    printf("Erreur d'ouverture.");

    return;
}
```

### Écriture du nom du réseau

```c
fprintf(file, "%s\n", net->name);
```

### Écriture du nombre d'appareils

```c
fprintf(file, "%d\n", net->count);
```

### Écriture des informations d'un appareil

```c
fprintf(file, "%s %d %d\n",
        net->devices[i].name,
        net->devices[i].type,
        net->devices[i].online);
```

### Écriture de la matrice

```c
for (i = 0; i < net->count; i++)
{
    for (j = 0; j < net->count; j++)
    {
        fprintf(file, "%d ", net->matrix[i][j]);
    }

    fprintf(file, "\n");
}
```

### Fermeture du fichier

```c
fclose(file);
```

---

## 19.2. Chargement

```c
file = fopen(SAVE_FILE, "r");
```

Le mode `"r"` signifie lecture.

Au lieu de modifier directement la structure actuelle, nous utilisons une structure temporaire.

```c
Network temp;
```

Le programme vérifie notamment :

- Le nombre d'appareils.
- Les types d'appareils.
- Les états des appareils.
- La validité des noms.
- L'unicité des noms.
- Les valeurs de latence.
- La symétrie de la matrice.
- La nullité de la diagonale.

Si les informations sont valides :

```c
*net = temp;
```

La structure temporaire remplace le réseau actuel.

### Pourquoi utiliser une structure temporaire ?

Si le fichier contient une erreur, il serait dangereux de modifier directement le réseau actuel avant d'avoir vérifié toutes les informations.

La structure temporaire permet de conserver l'ancien réseau tant que le chargement n'est pas validé.

---

# 20. Réseau de démonstration

La fonction :

```c
void loadDemo(Network *net)
```

Crée automatiquement le réseau de démonstration.

Elle commence par initialiser le réseau.

```c
initializeNetwork(net);
```

Elle lui attribue un nom :

```c
strcpy(net->name, "UniversityLab");
```

Elle définit ensuite le nombre d'appareils.

```c
net->count = 7;
```

Les appareils sont créés avec des instructions telles que :

```c
net->devices[0] = (Device){"Router1", 1, 1};
```

Cette syntaxe C99 est appelée un **littéral composé**.

Elle est conceptuellement équivalente à :

```c
strcpy(net->devices[0].name, "Router1");

net->devices[0].type = 1;

net->devices[0].online = 1;
```

Les connexions sont ensuite créées.

```c
setConnection(net, 0, 1, 50);

setConnection(net, 1, 4, 40);

setConnection(net, 0, 2, 5);

setConnection(net, 2, 3, 10);

setConnection(net, 3, 4, 5);

setConnection(net, 0, 5, 2);

setConnection(net, 0, 6, 3);
```

Le réseau de démonstration utilise exactement les mêmes structures et algorithmes que les réseaux construits manuellement.

Seule sa configuration initiale est prédéfinie.

Le schéma ASCII de cette démonstration est également prédéfini : il n'est pas généré automatiquement pour n'importe quelle matrice.

---

# 21. Tableau récapitulatif des fonctions

Ce tableau permet de retrouver rapidement le rôle de chaque fonction pendant les révisions.

## Interface et saisie

| Fonction | Rôle |
|---|---|
| `line()` | Afficher une ligne de séparation |
| `title()` | Afficher un titre |
| `logo()` | Afficher l'en-tête de l'application |
| `pauseProgram()` | Attendre la confirmation de l'utilisateur |
| `readLine()` | Lire une ligne de caractères |
| `readInt()` | Lire et valider un entier |
| `readName()` | Lire et valider un nom |

## Gestion du réseau

| Fonction | Rôle |
|---|---|
| `initializeNetwork()` | Initialiser le réseau |
| `getType()` | Convertir un numéro de type en texte |
| `nameExists()` | Vérifier l'existence d'un nom |
| `createNetwork()` | Créer un réseau vide |
| `displayDevices()` | Afficher les appareils |
| `addDevice()` | Ajouter un appareil |
| `removeDevice()` | Supprimer un appareil et actualiser la matrice |

## Gestion des connexions

| Fonction | Rôle |
|---|---|
| `setConnection()` | Modifier deux cases symétriques de la matrice |
| `selectPair()` | Sélectionner deux appareils |
| `connectDevices()` | Créer ou modifier une connexion |
| `disconnectDevices()` | Supprimer définitivement une connexion |
| `displayConnections()` | Afficher les connexions |
| `displayMatrix()` | Afficher la matrice d'adjacence |
| `displayNetwork()` | Afficher la configuration complète |

## Algorithmes

| Fonction | Rôle |
|---|---|
| `isAvailable()` | Vérifier la disponibilité d'une connexion |
| `buildPath()` | Reconstruire un chemin |
| `bfs()` | Rechercher le minimum de sauts |
| `dijkstra()` | Rechercher la latence minimale |
| `displayPath()` | Afficher un chemin |
| `compareAlgorithms()` | Comparer BFS et Dijkstra |

## Diagnostic et simulation

| Fonction | Rôle |
|---|---|
| `healthBar()` | Afficher le taux de connectivité |
| `diagnoseNetwork()` | Diagnostiquer le réseau |
| `changeDeviceStatus()` | Modifier l'état d'un appareil |
| `changeCableStatus()` | Modifier l'état d'un câble |
| `restoreNetwork()` | Restaurer toutes les pannes simulées |

## Fichiers

| Fonction | Rôle |
|---|---|
| `saveNetwork()` | Sauvegarder le réseau |
| `readFileInt()` | Lire et valider un entier dans un fichier |
| `validFileName()` | Vérifier la validité d'un nom enregistré |
| `readNetworkFile()` | Lire et valider une configuration |
| `loadNetwork()` | Charger un réseau sauvegardé |

## Menus

| Fonction | Rôle |
|---|---|
| `loadDemo()` | Créer le réseau de démonstration |
| `deviceMenu()` | Gérer le menu des appareils |
| `connectionMenu()` | Gérer le menu des connexions |
| `pathMenu()` | Gérer les recherches de chemins |
| `failureMenu()` | Gérer la simulation des pannes |
| `main()` | Contrôler l'ensemble du programme |

---

# 22. Complexité algorithmique

Nous utilisons les notations suivantes :

```text
V = Nombre de sommets (appareils)

E = Nombre d'arêtes (connexions)
```

## Comprendre les principales complexités

### O(1) — Complexité constante

Le nombre d'opérations ne dépend pas de la taille du réseau.

```c
net->matrix[a][b] = 10;
```

### O(V) — Complexité linéaire

Le programme peut parcourir tous les appareils une fois.

```c
for (i = 0; i < net->count; i++)
```

### O(V²) — Complexité quadratique

Le programme effectue deux parcours imbriqués.

```c
for (i = 0; i < net->count; i++)
{
    for (j = 0; j < net->count; j++)
    {
        /* Traitement */
    }
}
```

### O(V³) — Complexité cubique

Une opération de complexité O(V²) est répétée jusqu'à V fois.

C'est le cas du diagnostic complet dans notre programme.

---

## Tableau des complexités

| Opération | Complexité | Justification |
|---|---|---|
| Accéder à un appareil | O(1) | Accès direct au tableau |
| Accéder à une connexion | O(1) | Accès direct à la matrice |
| Ajouter une connexion | O(1) | Deux affectations |
| Supprimer une connexion | O(1) | Deux affectations |
| Rechercher un nom | O(V) | Parcours du tableau |
| Ajouter un appareil | O(V) | Vérification des doublons |
| Supprimer un appareil | O(V²) | Décalage de la matrice |
| Afficher les appareils | O(V) | Une boucle |
| Afficher la matrice | O(V²) | Deux boucles imbriquées |
| BFS | O(V²) | Parcours des lignes de la matrice |
| Dijkstra | O(V²) | Recherche du minimum et parcours des voisins |
| Reconstruire un chemin | O(V) | Parcours des prédécesseurs |
| Diagnostic complet | O(V³) | Plusieurs exécutions de BFS |
| Sauvegarde | O(V²) | Écriture de la matrice |
| Chargement | O(V²) | Lecture et validation du réseau |

## Complexité mémoire

La matrice contient :

```text
20 × 20 = 400 entiers
```

En supposant qu'un entier occupe quatre octets :

```text
400 × 4 = 1600 octets
```

La représentation matricielle du graphe nécessite un espace de O(V²) lorsque l'on considère une capacité maximale évolutive.

Dans la version actuelle, l'espace nécessaire pour 20 appareils est réservé dès le départ.

---

# 23. Exercices pour préparer la défense du code

L'enseignant pourrait demander une modification directement pendant la soutenance.

Les exercices suivants permettent de s'y préparer.

## Exercice 1 — Modifier la capacité maximale

Trouver :

```c
#define MAX_DEVICES 20
```

Remplacer par :

```c
#define MAX_DEVICES 30
```

Recompiler le programme.

### Questions

- Quels tableaux sont automatiquement agrandis ?
- Quelle est la nouvelle taille de la matrice ?
- La valeur de `INF` est-elle toujours suffisante ?

Réponse attendue pour la mémoire de la matrice :

```text
30 × 30 × 4 = 3600 octets
```

En supposant qu'un entier occupe quatre octets.

---

## Exercice 2 — Modifier une latence

Dans la fonction `loadDemo()`, remplacer :

```c
setConnection(net, 0, 1, 50);
```

Par :

```c
setConnection(net, 0, 1, 5);
```

Comparer à nouveau BFS et Dijkstra.

Résultats attendus :

```text
BFS      = 5 + 40 = 45 ms

Dijkstra = 5 + 10 + 5 = 20 ms
```

Expliquer pourquoi les chemins sélectionnés n'ont pas changé.

---

## Exercice 3 — Faire en sorte que les deux algorithmes choisissent le même chemin

Modifier les deux premières connexions de démonstration.

```c
setConnection(net, 0, 1, 5);

setConnection(net, 1, 4, 5);
```

Le chemin passant par SwitchA coûte maintenant :

```text
5 + 5 = 10 ms
```

L'autre chemin coûte toujours :

```text
5 + 10 + 5 = 20 ms
```

Les deux algorithmes doivent maintenant choisir le chemin passant par SwitchA.

---

## Exercice 4 — Comprendre les pannes

Retrouver :

```c
net->devices[id].online = status;
```

Expliquer ce qui se passe lorsque `status` vaut zéro, puis lorsqu'il vaut un.

Identifier ensuite la fonction empêchant les algorithmes d'utiliser un appareil désactivé.

Réponse :

```c
isAvailable()
```

---

## Exercice 5 — Expliquer un pointeur

Considérons :

```c
void example(Network *net)
{
    net->count++;
}
```

Répondre aux questions suivantes :

1. Quel est le type de `net` ?
2. Pourquoi utilise-t-on l'opérateur `->` ?
3. Quelle variable est modifiée ?
4. Comment appeler cette fonction ?
5. Que se passerait-il si la structure était passée par valeur ?

---

## Exercice 6 — Exécuter manuellement BFS

```text
          A
         / \
        B   C
       /     \
      D       E
```

En commençant par A :

1. Écrire le contenu initial de la file.
2. Explorer A.
3. Explorer B.
4. Explorer C.
5. Déterminer le prédécesseur de E.
6. Reconstruire le chemin de A vers E.

Résultat attendu :

```text
A → C → E
```

---

## Exercice 7 — Exécuter manuellement Dijkstra

```text
             8
       A -------- B
       |          |
     2 |          | 1
       |          |
       C -------- D
             2
```

Déterminer le chemin de coût minimal entre A et B.

Chemins possibles :

```text
A → B = 8

A → C → D → B = 2 + 2 + 1
```

Résultat attendu :

```text
A → C → D → B

Coût total = 5
```

Construire le tableau des distances après chaque itération.

---

# 24. Résumé final à mémoriser

```text
LES STRUCTURES
    Permettent de regrouper les informations.

LES TABLEAUX
    Permettent de stocker plusieurs appareils.

LA MATRICE D'ADJACENCE
    Représente les connexions et leurs poids.

LES POINTEURS
    Permettent d'accéder à la structure originale.

BFS
    Recherche le chemin comportant le moins de sauts.

LA FILE
    Organise l'ordre d'exploration de BFS.

DIJKSTRA
    Recherche le chemin de coût total minimal.

LE TABLEAU DES PREDECESSEURS
    Mémorise comment chaque sommet a été atteint.

LA RECONSTRUCTION DU CHEMIN
    Permet de retrouver le chemin sélectionné.

LA SIMULATION DE PANNES
    Rend temporairement certains éléments indisponibles.

LE DIAGNOSTIC
    Détermine les appareils accessibles et les pannes.

LA MANIPULATION DES FICHIERS
    Permet de conserver les configurations.
```

## Les cinq fonctions les plus importantes

| Priorité | Fonction | Pourquoi ? |
|---:|---|---|
| 1 | `bfs()` | Comprendre le parcours en largeur et les files |
| 2 | `dijkstra()` | Comprendre la recherche du coût minimal |
| 3 | `isAvailable()` | Comprendre la gestion des pannes |
| 4 | `buildPath()` | Comprendre la reconstruction des chemins |
| 5 | `diagnoseNetwork()` | Comprendre le diagnostic de connectivité |

## Les cinq phrases essentielles

1. Notre réseau est représenté par un graphe pondéré non orienté.
2. Les appareils représentent les sommets et les connexions représentent les arêtes.
3. BFS minimise le nombre d'arêtes traversées.
4. Dijkstra minimise la somme des poids des arêtes.
5. Les pannes simulées rendent certains sommets ou certaines arêtes indisponibles sans supprimer définitivement leurs informations.

---

**Fin du document d'explication du code.**

---
---

# Petit bonus — Vocabulaire technique anglais/français

Comme votre programme utilise des identifiants anglais, cette fiche vous sera particulièrement utile pendant la soutenance.

| Anglais | Français |
|---|---|
| Network | Réseau |
| Network topology | Topologie du réseau |
| Device | Appareil / Équipement |
| Router | Routeur |
| Switch | Commutateur |
| Computer | Ordinateur |
| Server | Serveur |
| Connection | Connexion / Liaison |
| Latency | Latence |
| Delay | Délai |
| Graph | Graphe |
| Vertex / Node | Sommet / Nœud |
| Edge | Arête |
| Weight | Poids |
| Weighted graph | Graphe pondéré |
| Undirected graph | Graphe non orienté |
| Adjacency matrix | Matrice d'adjacence |
| Adjacency list | Liste d'adjacence |
| Path | Chemin |
| Shortest path | Plus court chemin |
| Hop | Saut |
| Source | Sommet source |
| Destination | Sommet destination |
| Neighbour | Voisin |
| Previous | Prédécesseur |
| Visited | Visité |
| Reachable | Accessible / Atteignable |
| Unreachable | Inaccessible |
| Connectivity | Connectivité |
| Failure | Panne / Défaillance |
| Recovery | Rétablissement |
| Restore | Restaurer |
| Breadth-First Search | Parcours en largeur |
| Depth-First Search | Parcours en profondeur |
| Queue | File |
| Stack | Pile |
| Array | Tableau |
| Structure | Structure |
| Pointer | Pointeur |
| Memory address | Adresse mémoire |
| Parameter passing | Passage de paramètres |
| Time complexity | Complexité temporelle |
| Space complexity | Complexité spatiale |
| File handling | Manipulation des fichiers |
| Input validation | Validation des saisies |
| Return value | Valeur de retour |
| Path reconstruction | Reconstruction du chemin |
| Edge relaxation | Relaxation des arêtes |
| Priority queue | File de priorité |

---

# Mon conseil personnel pour votre soutenance

Honnêtement, maintenant que je sais que vous présentez en français, je vous recommande de ne surtout pas apprendre le discours entièrement par cœur.

Par exemple, au lieu de réciter :

> « Notre implémentation algorithmique repose sur une représentation matricielle d'un graphe pondéré non orienté permettant l'optimisation des coûts de parcours... »

Dites simplement :

> « Nous avons représenté notre réseau sous forme de graphe. Chaque appareil représente un sommet, chaque connexion représente une arête et chaque latence représente le poids de cette arête. Pour stocker ces informations en C, nous avons utilisé un tableau à deux dimensions. »

Les deux formulations expriment une idée similaire, mais la deuxième montre beaucoup mieux que vous comprenez réellement votre travail.

Et surtout, **pendant la soutenance, ne dites pas que Dijkstra est meilleur que BFS**. Dites qu'ils répondent à deux objectifs différents. C'est une nuance qui peut vraiment faire bonne impression auprès de l'enseignant.

Vous avez maintenant les trois documents en français. Il ne vous manque essentiellement plus que le PowerPoint et une répétition générale de la soutenance.

Et par pitié, vérifiez qu'on ne doit pas finalement présenter en arabe la veille de la soutenance. 😭😂