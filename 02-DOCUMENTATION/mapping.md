# Correspondance entre `03-EXPLICATION-CODE.md` et l'architecture modulaire

Ce fichier fait le lien entre les sections de `03-EXPLICATION-CODE.md` (écrit initialement pour le fichier unique `main_fr.c`) et la nouvelle structure modulaire `01-CODE SOURCE/include/` + `01-CODE SOURCE/src/`.

> **Note sur les branches :**
> - `main` : version console modulaire (stable, sans Raylib ni réparation guidée).
> - `feat/smart-restore` : `main` + plan de réparation recommandé (`buildRepairPlan`, `applyRepair`, `smartRestore`).
> - `feat/raylib-gui` : `main` + réparation guidée + interface graphique Raylib (`src/gui.c`).

---

## 1. Correspondance des sections

| Section dans `03-EXPLICATION-CODE.md` | Ancien emplacement | Nouveau fichier (module) | Fonctions / éléments clés |
|---|---|---|---|
| **§4** Les constantes | `main_fr.c` | `include/types.h` | `MAX_DEVICES`, `MAX_NAME`, `MAX_LATENCY`, `INF`, `SAVE_FILE` |
| **§5** Les structures de données | `main_fr.c` | `include/types.h` | `Device`, `Network`, `PathResult` |
| **§7** Fonction principale `main()` | `main_fr.c` | `src/main.c` | `main()` |
| **§8** Initialisation du réseau | `main_fr.c` | `src/network.c` (`include/network.h`) | `initializeNetwork()` |
| **§9** Validation des saisies | `main_fr.c` | `src/ui.c` (`include/ui.h`) | `line()`, `title()`, `logo()`, `readLine()`, `readInt()`, `readName()`, `pauseProgram()` |
| **§10** Gestion des appareils | `main_fr.c` | `src/network.c` (`include/network.h`) | `getType()`, `nameExists()`, `createNetwork()`, `displayDevices()`, `addDevice()`, `removeDevice()` |
| **§11–§12** Matrice & connexions | `main_fr.c` | `src/network.c` (`include/network.h`) | `setConnection()`, `selectPair()`, `connectDevices()`, `disconnectDevices()`, `displayConnections()`, `displayMatrix()`, `displayNetwork()` |
| **§13.1–§13.2** Simulation de pannes | `main_fr.c` | `src/diagnostics.c` (`include/diagnostics.h`) | `changeDeviceStatus()`, `changeCableStatus()`, `restoreNetwork()` |
| **§13.3** Disponibilité d'une connexion | `main_fr.c` | `src/algorithms.c` (`include/algorithms.h`) | `isAvailable()` |
| **§14** Algorithme BFS | `main_fr.c` | `src/algorithms.c` (`include/algorithms.h`) | `bfs()` |
| **§15** Algorithme de Dijkstra | `main_fr.c` | `src/algorithms.c` (`include/algorithms.h`) | `dijkstra()` |
| **§16** Reconstruction du chemin | `main_fr.c` | `src/algorithms.c` (`include/algorithms.h`) | `buildPath()`, `displayPath()` |
| **§17** Comparaison BFS / Dijkstra | `main_fr.c` | `src/algorithms.c` (`include/algorithms.h`) | `compareAlgorithms()` |
| **§18** Diagnostic du réseau | `main_fr.c` | `src/diagnostics.c` (`include/diagnostics.h`) | `healthBar()`, `diagnoseNetwork()` |
| **§19** Manipulation des fichiers | `main_fr.c` | `src/storage.c` (`include/storage.h`) | `saveNetwork()`, `readFileInt()`, `validFileName()`, `readNetworkFile()`, `loadNetwork()` |
| **§20** Réseau de démonstration | `main_fr.c` | `src/storage.c` (`include/storage.h`) | `loadDemo()` (`UniversityLab`) |
| **§21** Menus interactifs | `main_fr.c` | `src/menus.c` (`include/menus.h`) | `deviceMenu()`, `connectionMenu()`, `pathMenu()`, `failureMenu()` |

*(Les sections **§1–§3**, **§6**, **§22–§24** portent sur les concepts C, la complexité et les exercices de soutenance : elles restent directement valables.)*

---

## 2. Ajouts récents non couverts dans `03-EXPLICATION-CODE.md`

| Ajout | Branche(s) | Fichier(s) | Rôle |
|---|---|---|---|
| **Compilation modulaire** | `main`, `feat/smart-restore`, `feat/raylib-gui` | `01-CODE SOURCE/Makefile` | Cibles `make`, `make run`, `make clean` (et `make gui` / `make run-gui` sur `feat/raylib-gui`). |
| **`writeNetworkFile()`** | `feat/raylib-gui` | `include/storage.h`, `src/storage.c` | Écriture de `network.txt` sans messages console, partagée entre CLI et GUI. |
| **Réparation guidée (Smart Restore)** | `feat/smart-restore`, `feat/raylib-gui` | `include/diagnostics.h`, `src/diagnostics.c`, `src/menus.c` | `RepairOption`, `countReachable()`, `buildRepairPlan()`, `applyRepair()`, `smartRestore()` (menu `[6]` dans `failureMenu`). |
| **Interface graphique Raylib** | `feat/raylib-gui` | `src/gui.c`, `README-GUI.md` | Visualisation interactive du graphe, glisser-déposer, clic droit panne/réparation, surbrillance BFS/Dijkstra, barre de santé, halo `#1` et bouton **Reparer #1**. |

---

## 3. Quoi ouvrir vite pendant la soutenance

| Question du jury | Fichier à ouvrir |
|---|---|
| *« Où sont définies vos structures ? »* | `01-CODE SOURCE/include/types.h` |
| *« Comment évitez-vous les bugs de saisie ? »* | `01-CODE SOURCE/src/ui.c` (`readLine`, `readInt`, `readName`) |
| *« Montrez-moi BFS et Dijkstra »* | `01-CODE SOURCE/src/algorithms.c` (`bfs`, `dijkstra`, `buildPath`) |
| *« Comment simulez-vous une panne de câble ? »* | `01-CODE SOURCE/src/diagnostics.c` (`changeCableStatus`, poids négatif) |
| *« Comment calculez-vous la priorité de réparation ? »* | `01-CODE SOURCE/src/diagnostics.c` (`buildRepairPlan`, `applyRepair`) |
| *« Comment validez-vous `network.txt` ? »* | `01-CODE SOURCE/src/storage.c` (`readNetworkFile`, structure temporaire) |
| *« Où est la boucle graphique Raylib ? »* | `01-CODE SOURCE/src/gui.c` (`main`, `drawGraph`, `handleInput`, `repairRecommended`) |
