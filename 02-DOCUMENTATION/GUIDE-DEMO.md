# Comment utiliser la présentation ?

Une fois le fichier enregistré et ouvert dans votre navigateur, vous pouvez utiliser les commandes suivantes.

## Raccourcis clavier

| Touche | Action |
| :--- | :--- |
| `→` | Diapositive suivante |
| `←` | Diapositive précédente |
| `Espace` | Diapositive suivante |
| `F` | Activer ou désactiver le plein écran |
| `F11` | Plein écran du navigateur, selon le système |
| `N` | Afficher ou masquer les notes de présentation |
| `Home` | Première diapositive |
| `End` | Dernière diapositive |
| `Échap` | Fermer les notes ou quitter le plein écran |
| `Ctrl + P` | Exporter en PDF |
| `Alt + Tab` | Basculer vers l'application C |

## La fonctionnalité qui va vous sauver pendant les révisions : la touche `N` 😂

J'ai intégré directement dans chaque diapositive le discours que vous devez prononcer.

Par exemple, lorsque vous êtes sur la diapositive consacrée à **Dijkstra** et que vous appuyez sur `N`, une fenêtre apparaît avec un texte de ce type :

> **ÉTUDIANT 2 — 75 secondes**
>
> Contrairement à BFS, Dijkstra tient compte des poids des arêtes.
>
> Nous initialisons la distance de la source à zéro et toutes les autres distances à l'infini.
>
> À chaque itération, nous sélectionnons le sommet non visité possédant la plus petite distance connue.
>
> Nous vérifions ensuite si un passage par ce sommet améliore la distance de ses voisins. Cette opération est appelée relaxation.

Appuyez une deuxième fois sur `N` pour revenir à la diapositive.

Vous pouvez ainsi vous entraîner sans devoir constamment consulter un autre document.

> **Attention :** les notes sont affichées directement sur la présentation. Si votre écran est dupliqué sur le vidéoprojecteur, l'enseignant pourra également les voir. Utilisez-les principalement pendant vos répétitions.

---

## 6. Organisation finale de votre dossier à remettre

Je vous recommande de préparer quelque chose comme ceci :

```text
📁 NetRescue-Analyser
│
├── 📁 Code-Source
│   ├── main.c
│   └── network.txt
│
├── 📁 Executable
│   └── NetRescue.exe
│
├── 📁 Documentation
│   ├── 01-GUIDE-UTILISATION.pdf
│   ├── 02-GUIDE-SOUTENANCE.pdf
│   └── 03-EXPLICATION-CODE.pdf
│
├── 📁 Presentation
│   ├── Presentation-NetRescue.html
│   └── NetRescue-Analyser-Soutenance.pdf
│
└── 📄 README.md
```

La présentation HTML peut être ouverte directement sans serveur, sans Internet et sans PowerPoint. Le PDF servira de solution de secours si l'ordinateur de la salle rencontre un problème.

---

## 7. Ce que je vous conseille pour le jour de la soutenance

Préparez trois fenêtres avant de commencer :

| Fenêtre | Contenu |
| :---: | :--- |
| **1** | Présentation HTML en plein écran |
| **2** | Application NetRescue Analyser déjà compilée |
| **3** | Code source ouvert dans votre IDE |

Lorsque vous arrivez à la **diapositive 11**, dites :

> *Maintenant que nous avons présenté les différentes notions théoriques ainsi que les choix techniques effectués lors du développement de notre application, nous allons passer à une démonstration pratique.*

Puis utilisez `Alt + Tab` pour ouvrir l'application.

Après la démonstration, revenez à la présentation pour afficher la conclusion.

---

## Votre fiche de secours

Gardez ces informations à proximité pendant vos répétitions :

```text
╔══════════════════════════════════════════╗
║        NETRESCUE — DEMONSTRATION         ║
╠══════════════════════════════════════════╣
║                                          ║
║ Charger le réseau         8              ║
║ Afficher le réseau        4              ║
║ Comparer les algorithmes  5 → 4 → 1 → 5  ║
║                                          ║
║ BFS                       90 ms          ║
║ Dijkstra                  20 ms          ║
║ Réduction                 77,78 %        ║
║                                          ║
║ Désactiver SwitchB        7 → 1 → 3      ║
║ Dijkstra                  5 → 3 → 1 → 5  ║
║ Résultat                  90 ms          ║
║                                          ║
║ Désactiver SwitchA        7 → 1 → 2      ║
║ Diagnostic                6 → 1          ║
║ Résultat                  33,3 %         ║
║                                          ║
║ Restaurer                 7 → 5          ║
║ Diagnostic                6 → 1          ║
║ Résultat                  100 %          ║
║                                          ║
║ Sauvegarder               9              ║
║                                          ║
╚══════════════════════════════════════════╝
```

---

Voilà, vous avez désormais un projet complet, sa documentation en français et une présentation interactive avec les discours intégrés.

Il ne vous reste plus qu'à personnaliser la page de garde, compiler et tester le programme, puis répéter la soutenance ensemble.

Et surtout, maintenant que le projet est suffisamment complet, n'ajoutez plus de fonctionnalités supplémentaires avant les examens. Je vous connais, vous allez encore revenir demain avec *« et si on ajoutait l'algorithme de Floyd-Warshall et un arbre couvrant minimal avec Kruskal ? »* 😭😂