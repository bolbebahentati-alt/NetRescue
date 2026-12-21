from pathlib import Path
import re

source = Path("main.c").read_text(encoding="utf-8")

translations = {
    # Interface principale
    "Network Simulation & Diagnostics":
        "Simulation et diagnostic de reseaux",
    "Current network": "Reseau actuel",
    "Devices": "Appareils",
    "NETWORK MANAGEMENT": "GESTION DU RESEAU",
    "NETWORK ANALYSIS": "ANALYSE DU RESEAU",
    "FILE MANAGEMENT": "GESTION DES FICHIERS",
    "Create new network": "Creer un nouveau reseau",
    "Manage devices": "Gerer les appareils",
    "Manage connections": "Gerer les connexions",
    "Display network": "Afficher le reseau",
    "Pathfinding center": "Centre de recherche de chemins",
    "Run network diagnosis": "Lancer un diagnostic du reseau",
    "Failure simulation and repair":
        "Simulation de pannes et reparation",
    "Load demonstration network":
        "Charger le reseau de demonstration",
    "Save network": "Sauvegarder le reseau",
    "Load saved network": "Charger un reseau sauvegarde",
    "Exit": "Quitter",
    "Enter your choice: ": "Entrez votre choix : ",
    "Choice: ": "Votre choix : ",
    "Return": "Retour",
    "Press ENTER to continue...":
        "Appuyez sur ENTREE pour continuer...",
    "Thank you for using NetRescue!":
        "Merci d'avoir utilise NetRescue !",

    # Reseau
    "CREATE NEW NETWORK": "CREER UN NOUVEAU RESEAU",
    "The current network will be replaced.":
        "Le reseau actuel sera remplace.",
    "Continue? (1=Yes, 0=No): ":
        "Continuer ? (1=Oui, 0=Non) : ",
    "Enter network name: ": "Entrez le nom du reseau : ",
    "Network created successfully.":
        "Reseau cree avec succes.",
    "NETWORK INFORMATION": "INFORMATIONS DU RESEAU",
    "Network name": "Nom du reseau",
    "NewNetwork": "NouveauReseau",

    # Appareils
    "DEVICE MANAGEMENT": "GESTION DES APPAREILS",
    "ADD DEVICE": "AJOUT D'UN APPAREIL",
    "REMOVE DEVICE": "SUPPRESSION D'UN APPAREIL",
    "Add device": "Ajouter un appareil",
    "Remove device": "Supprimer un appareil",
    "Display devices": "Afficher les appareils",
    "Select device type: ": "Type d'appareil : ",
    "Enter device name: ": "Nom de l'appareil : ",
    "Device name already exists.":
        "Ce nom existe deja.",
    "Device added successfully.":
        "Appareil ajoute avec succes.",
    "Device ID to remove: ": "ID de l'appareil a supprimer : ",
    "Device ID: ": "ID de l'appareil : ",
    "Select device ID: ": "Selectionnez l'ID de l'appareil : ",
    "Device removed.": "Appareil supprime.",
    "Device IDs have been updated.":
        "Les identifiants ont ete actualises.",
    "No devices available.": "Aucun appareil disponible.",
    "Maximum device capacity reached.":
        "Capacite maximale atteinte.",
    "Removing": "Suppression de",
    "Router": "Routeur",
    "Switch": "Commutateur",
    "Computer": "Ordinateur",
    "Server": "Serveur",
    "Printer": "Imprimante",
    "Unknown": "Inconnu",
    "NAME": "NOM",
    "STATUS": "ETAT",
    "ONLINE": "EN LIGNE",
    "OFFLINE": "HORS LIGNE",
    "is now": "est maintenant",

    # Connexions
    "CONNECTION MANAGEMENT": "GESTION DES CONNEXIONS",
    "ADD OR MODIFY CONNECTION":
        "AJOUT OU MODIFICATION D'UNE CONNEXION",
    "REMOVE CONNECTION": "SUPPRESSION D'UNE CONNEXION",
    "CONNECTION LIST": "LISTE DES CONNEXIONS",
    "Add or modify connection":
        "Ajouter ou modifier une connexion",
    "Remove connection": "Supprimer une connexion",
    "Display connections": "Afficher les connexions",
    "Display adjacency matrix":
        "Afficher la matrice d'adjacence",
    "Source device ID: ": "ID de l'appareil source : ",
    "Destination device ID: ": "ID de l'appareil destination : ",
    "Latency in ms (1-999): ": "Latence en ms (1-999) : ",
    "Connection saved.": "Connexion enregistree.",
    "Connection removed.": "Connexion supprimee.",
    "Connection does not exist.":
        "Cette connexion n'existe pas.",
    "At least two devices are required.":
        "Deux appareils au minimum sont necessaires.",
    "Select two different devices.":
        "Selectionnez deux appareils differents.",
    "Total installed connections":
        "Nombre total de connexions",
    "FAILED CABLE": "CABLE EN PANNE",
    "DEVICE OFFLINE": "APPAREIL HORS LIGNE",
    "ACTIVE": "ACTIVE",
    "WEIGHTED ADJACENCY MATRIX":
        "MATRICE D'ADJACENCE PONDEREE",
    "No connection": "Aucune connexion",
    "Positive": "Positif",
    "Negative": "Negatif",
    "Connection latency": "Latence de connexion",
    "Failed cable": "Cable en panne",

    # Algorithmes
    "PATHFINDING CENTER": "CENTRE DE RECHERCHE DE CHEMINS",
    "Test connectivity": "Tester la connectivite",
    "Minimum hops (BFS)": "Chemin avec le moins de sauts (BFS)",
    "Minimum latency (Dijkstra)":
        "Chemin de latence minimale (Dijkstra)",
    "Compare both algorithms":
        "Comparer les deux algorithmes",
    "BREADTH-FIRST SEARCH": "PARCOURS EN LARGEUR (BFS)",
    "DIJKSTRA ALGORITHM": "ALGORITHME DE DIJKSTRA",
    "ALGORITHM COMPARISON": "COMPARAISON DES ALGORITHMES",
    "No available path.": "Aucun chemin disponible.",
    "Path found!": "Chemin trouve !",
    "Total hops": "Nombre de sauts",
    "Total latency": "Latence totale",
    "Algorithm": "Algorithme",
    "Hops": "Sauts",
    "Latency": "Latence",
    "Latency saved": "Latence economisee",
    "Latency reduction": "Reduction de latence",
    "Comparison unavailable.": "Comparaison impossible.",
    "Dijkstra found a lower-latency path.":
        "Dijkstra a trouve un chemin de latence inferieure.",
    "Both paths have equal latency.":
        "Les deux chemins ont la meme latence.",
    "Devices are connected.":
        "Les appareils sont connectes.",
    "Devices are disconnected.":
        "Les appareils sont deconnectes.",

    # Diagnostic
    "AUTOMATIC NETWORK DIAGNOSIS":
        "DIAGNOSTIC AUTOMATIQUE DU RESEAU",
    "Select reference device ID: ":
        "Selectionnez l'ID de l'appareil de reference : ",
    "Analysing virtual network...":
        "Analyse du reseau virtuel...",
    "Reference device": "Appareil de reference",
    "DEVICE DIAGNOSIS": "DIAGNOSTIC DES APPAREILS",
    "CABLE DIAGNOSIS": "DIAGNOSTIC DES CABLES",
    "DIAGNOSTIC SUMMARY": "RAPPORT DE DIAGNOSTIC",
    "REFERENCE": "REFERENCE",
    "REACHABLE": "ACCESSIBLE",
    "UNREACHABLE": "INACCESSIBLE",
    "No failed cables.": "Aucun cable en panne.",
    "Total devices": "Nombre total d'appareils",
    "Online devices": "Appareils en ligne",
    "Offline devices": "Appareils hors ligne",
    "Failed cables": "Cables en panne",
    "Reachable devices": "Appareils accessibles",
    "Connectivity health": "Taux de connectivite",
    "Overall status": "Etat global",
    "HEALTHY": "BON ETAT",
    "WARNING": "AVERTISSEMENT",
    "DEGRADED": "DEGRADE",
    "CRITICAL": "CRITIQUE",
    "RECOMMENDATIONS": "RECOMMANDATIONS",
    "Restore offline devices.":
        "Reactiver les appareils hors ligne.",
    "Restore failed cables.":
        "Restaurer les cables en panne.",
    "Restore the reference device first.":
        "Reactiver d'abord l'appareil de reference.",
    "Review disconnected parts of the graph.":
        "Verifier les parties deconnectees du graphe.",
    "No connectivity problems detected.":
        "Aucun probleme de connectivite detecte.",

    # Simulation
    "FAILURE SIMULATION & REPAIR":
        "SIMULATION DE PANNES ET REPARATION",
    "Turn off device": "Desactiver un appareil",
    "Restore device": "Reactiver un appareil",
    "Simulate cable failure": "Simuler une panne de cable",
    "Restore cable": "Restaurer un cable",
    "Restore entire network": "Restaurer tout le reseau",
    "Cable does not exist.": "Ce cable n'existe pas.",
    "Cable failure simulated.": "Panne de cable simulee.",
    "Cable restored successfully.":
        "Cable restaure avec succes.",
    "All simulated failures restored.":
        "Toutes les pannes simulees ont ete corrigees.",
    "Permanently removed connections remain absent.":
        "Les connexions supprimees ne sont pas recreees.",

    # Fichiers
    "Cannot create save file.":
        "Impossible de creer le fichier de sauvegarde.",
    "Could not finish saving.":
        "Erreur lors de la sauvegarde.",
    "Network saved to": "Reseau sauvegarde dans",
    "Save file not found.":
        "Fichier de sauvegarde introuvable.",
    "Invalid network file.": "Fichier reseau invalide.",
    "Network loaded successfully.":
        "Reseau charge avec succes.",

    # Validation
    "Input too long.": "Saisie trop longue.",
    "Please enter a number.": "Veuillez saisir un nombre.",
    "Enter a number between %d and %d.":
        "Saisissez un nombre entre %d et %d.",
    "Maximum %d characters.":
        "Maximum %d caracteres.",
    "Use letters, numbers, _ or - only.":
        "Utilisez uniquement des lettres, chiffres, _ ou -.",

    # Demonstration
    "DEMONSTRATION NETWORK LOADED":
        "RESEAU DE DEMONSTRATION CHARGE",
    "Recommended algorithm comparison:":
        "Comparaison recommandee des algorithmes :",
    "Network": "Reseau",
    "Destination": "Destination",
    "Source": "Source",

    # Messages
    "SUCCESS": "SUCCES",
    "ERROR": "ERREUR",
    "FAILED": "ECHEC"
}

# Conservation des noms propres du reseau de demonstration.
protected_names = [
    "Router1", "SwitchA", "SwitchB",
    "SwitchC", "Server1", "PC1", "PC2",
    "UniversityLab", "network.txt"
]

for name in protected_names:
    translations[name] = name

# Les expressions longues sont traitees en premier.
pattern = re.compile(
    "|".join(
        re.escape(text)
        for text in sorted(translations, key=len, reverse=True)
    )
)

def translate_string(match):
    original = match.group(0)
    return pattern.sub(
        lambda item: translations[item.group(0)],
        original
    )

# Traduire uniquement les chaines de caracteres C.
translated = re.sub(
    r'"(?:\\.|[^"\\])*"',
    translate_string,
    source
)

Path("main_fr.c").write_text(translated, encoding="utf-8")

print("Traduction terminee : main_fr.c")