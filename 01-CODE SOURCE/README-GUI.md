# Interface graphique NetRescue (Raylib) — branche `feat/raylib-gui`

## Compiler et lancer

### Linux / macOS
```bash
cd "01-CODE SOURCE"
make gui
make run-gui
```

### Windows (w64devkit + Raylib)
```bash
cd "01-CODE SOURCE"
gcc -std=c99 -Wall -Wextra -Iinclude src/gui.c src/ui.c src/network.c src/algorithms.c src/diagnostics.c src/storage.c -o NetRescueGUI.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

> La version console reste inchangée : `make` / `make run`.

## Architecture
- `src/gui.c` : interface Raylib (dessin, souris, clavier, boutons, journal d'événements). Elle ne recalcule rien elle-même et réutilise le cœur modulaire (`include/types.h`, `network.c`, `algorithms.c`, `storage.c`).
- `src/storage.c` : `writeNetworkFile()` partagé entre la console et la GUI (le format `network.txt` est identique).

## Améliorations ajoutées sur la branche
- Intégration directe avec l'architecture modulaire `include/` + `src/` (`Makefile` avec cible `make gui`).
- Grille de fond subtile, couleurs par type d'appareil, ombres légères et anneaux de sélection (`selA` or, `selB` orange).
- Câbles en panne en **pointillés rouges** (`drawDashedLine`) pour une lecture immédiate.
- **Barre de santé** + état global (`BON ETAT`, `AVERTISSEMENT`, `DEGRADE`, `CRITIQUE`) en mode Diagnostic.
- **Gain de Dijkstra en %** affiché directement en mode Comparer.
- **Boutons d'analyse surlignés** pour montrer le mode actif.
- **Raccourci clic droit** sur un appareil ou un câble pour basculer panne / réparation.
- Indicateur `*` dans le titre si des modifications ne sont pas sauvegardées.
- Textes ASCII propres pour éviter les caractères accentués cassés dans la police bitmap par défaut de Raylib.
- Correction de la synchronisation de latence lors du clic sur un câble en mode d'analyse.

## Démonstration rapide
1. Cliquez sur `Router1` puis `Server1`, puis **Comparer** : `90 ms` (BFS) contre `20 ms` (Dijkstra, `-77.8%`).
2. Activez **Dijkstra**, puis **clic droit sur `SwitchB`** (ou sélection + *Panne / reparer*) : le chemin bascule de `20 ms` à `90 ms`.
3. **Clic droit sur `SwitchA`** : plus de communication (`IMPACT`).
4. Cliquez sur `Router1`, puis **Diagnostic** : `33.3%` (`CRITIQUE`).
5. **Tout reparer** : retour à `100%` (`BON ETAT`).
