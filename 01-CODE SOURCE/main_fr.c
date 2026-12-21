/*
    ====================================================
                    NETRESCUE ANALYSER
            Network Simulation & Diagnostics
                       Version 1.0
    ====================================================

    Authors:
        Student 1: Bolbeba Hentati
        Student 2: Mohamed Yassin Krichen

    Language: C99

    This application simulates a virtual network
    using a weighted undirected graph.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <errno.h>

/* ====================================================
                    CONSTANTS
   ==================================================== */

#define MAX_DEVICES 20
#define MAX_NAME 30
#define MAX_LATENCY 999
#define INF 1000000
#define SAVE_FILE "network.txt"

/* ====================================================
                    STRUCTURES
   ==================================================== */

typedef struct
{
    char name[MAX_NAME];
    int type;
    int online;

} Device;


typedef struct
{
    char name[MAX_NAME];

    Device devices[MAX_DEVICES];

    int matrix[MAX_DEVICES][MAX_DEVICES];

    int count;

} Network;


typedef struct
{
    int path[MAX_DEVICES];
    int length;
    int latency;
    int found;

} PathResult;


/* ====================================================
                INTERFACE FUNCTIONS
   ==================================================== */

void line(void)
{
    printf("====================================================\n");
}


void title(const char *text)
{
    printf("\n");
    line();
    printf("  %s\n", text);
    line();
}


void logo(void)
{
    printf("\n");

    line();

    printf("                                                    \n");
    printf("              NETRESCUE ANALYSER                    \n");
    printf("                                                    \n");
    printf("        Simulation et diagnostic de reseaux            \n");
    printf("                   Version 1.0                      \n");
    printf("                                                    \n");

    line();
}


/* ====================================================
                  INPUT VALIDATION
   ==================================================== */

/*
    Reads a complete line.

    If the input is too long, the remaining
    characters are removed from the input buffer.
*/

int readLine(char *buffer, int size)
{
    int c;

    if (fgets(buffer, size, stdin) == NULL)
        exit(0);

    if (strchr(buffer, '\n') == NULL)
    {
        c = getchar();

        if (c != '\n' && c != EOF)
        {
            while (c != '\n' && c != EOF)
                c = getchar();

            return 0;
        }
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    return 1;
}


/*
    Reads an integer between min and max.
*/

int readInt(const char *message, int min, int max)
{
    char buffer[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (!readLine(buffer, sizeof(buffer)))
        {
            printf("[ERREUR] Saisie trop longue.\n");
            continue;
        }

        errno = 0;

        value = strtol(buffer, &end, 10);

        if (end == buffer)
        {
            printf("[ERREUR] Veuillez saisir un nombre.\n");
            continue;
        }

        while (isspace((unsigned char)*end))
            end++;

        if (*end == '\0' &&
            errno != ERANGE &&
            value >= min &&
            value <= max)
        {
            return (int)value;
        }

        printf("[ERREUR] Saisissez un nombre entre %d et %d.\n",
               min, max);
    }
}


/*
    Names contain no spaces.
    This simplifies saving and loading files.
*/

void readName(const char *message, char *name)
{
    int valid;
    int i;

    while (1)
    {
        printf("%s", message);

        if (!readLine(name, MAX_NAME))
        {
            printf("[ERREUR] Maximum %d caracteres.\n",
                   MAX_NAME - 1);
            continue;
        }

        valid = strlen(name) > 0;

        for (i = 0; name[i] != '\0'; i++)
        {
            if (!isalnum((unsigned char)name[i]) &&
                name[i] != '_' &&
                name[i] != '-')
            {
                valid = 0;
            }
        }

        if (valid)
            return;

        printf("[ERREUR] Utilisez uniquement des lettres, chiffres, _ ou -.\n");
    }
}


void pauseProgram(void)
{
    char buffer[10];

    printf("\nAppuyez sur ENTREE pour continuer...");

    readLine(buffer, sizeof(buffer));
}


/* ====================================================
                  NETWORK FUNCTIONS
   ==================================================== */

void initializeNetwork(Network *net)
{
    *net = (Network){0};

    strcpy(net->name, "NouveauReseau");
}


/*
    Translate device type numbers into names.
*/

const char *getType(int type)
{
    switch (type)
    {
        case 1:
            return "Routeur";

        case 2:
            return "Commutateur";

        case 3:
            return "Ordinateur";

        case 4:
            return "Serveur";

        case 5:
            return "Imprimante";

        default:
            return "Inconnu";
    }
}


int nameExists(const Network *net, const char *name)
{
    int i;

    for (i = 0; i < net->count; i++)
    {
        if (strcmp(net->devices[i].name, name) == 0)
            return 1;
    }

    return 0;
}


void createNetwork(Network *net)
{
    int choice;

    title("CREER UN NOUVEAU RESEAU");

    if (net->count > 0)
    {
        printf("Le reseau actuel sera remplace.\n");

        choice = readInt("Continuer ? (1=Oui, 0=Non) : ", 0, 1);

        if (choice == 0)
            return;
    }

    initializeNetwork(net);

    readName("Entrez le nom du reseau : ", net->name);

    printf("\n[SUCCES] Reseau cree avec succes.\n");
}


void displayDevices(const Network *net)
{
    int i;

    printf("\n%-5s %-29s %-12s %-10s\n",
           "ID", "NOM", "TYPE", "ETAT");

    printf("------------------------------------------------------------\n");

    for (i = 0; i < net->count; i++)
    {
        printf("%-5d %-29s %-12s %-10s\n",
               i + 1,
               net->devices[i].name,
               getType(net->devices[i].type),
               net->devices[i].online ? "EN LIGNE" : "HORS LIGNE");
    }

    if (net->count == 0)
        printf("Aucun appareil disponible.\n");
}


void addDevice(Network *net)
{
    Device device;

    title("AJOUT D'UN APPAREIL");

    if (net->count >= MAX_DEVICES)
    {
        printf("[ERREUR] Capacite maximale atteinte.\n");
        return;
    }

    printf("[1] Routeur\n");
    printf("[2] Commutateur\n");
    printf("[3] Ordinateur\n");
    printf("[4] Serveur\n");
    printf("[5] Imprimante\n");

    device.type = readInt("\nType d'appareil : ", 1, 5);

    readName("Nom de l'appareil : ", device.name);

    if (nameExists(net, device.name))
    {
        printf("[ERREUR] Ce nom existe deja.\n");
        return;
    }

    device.online = 1;

    net->devices[net->count] = device;

    net->count++;

    printf("\n[SUCCES] Appareil ajoute avec succes.\n");
    printf("ID de l'appareil : %d\n", net->count);
}


void removeDevice(Network *net)
{
    int id;
    int i;
    int j;
    int oldCount;

    title("SUPPRESSION D'UN APPAREIL");

    if (net->count == 0)
    {
        printf("Aucun appareil disponible.\n");
        return;
    }

    displayDevices(net);

    id = readInt("\nID de l'appareil a supprimer : ", 1, net->count) - 1;

    oldCount = net->count;

    printf("\nSuppression de %s...\n", net->devices[id].name);

    /* Shift devices to the left */

    for (i = id; i < oldCount - 1; i++)
    {
        net->devices[i] = net->devices[i + 1];
    }

    /* Shift matrix rows */

    for (i = id; i < oldCount - 1; i++)
    {
        for (j = 0; j < oldCount; j++)
        {
            net->matrix[i][j] = net->matrix[i + 1][j];
        }
    }

    /* Shift matrix columns */

    for (i = 0; i < oldCount - 1; i++)
    {
        for (j = id; j < oldCount - 1; j++)
        {
            net->matrix[i][j] = net->matrix[i][j + 1];
        }
    }

    net->count--;

    /* Clear unused row and column */

    for (i = 0; i < MAX_DEVICES; i++)
    {
        net->matrix[net->count][i] = 0;
        net->matrix[i][net->count] = 0;
    }

    printf("[SUCCES] Appareil supprime.\n");
    printf("Les identifiants ont ete actualises.\n");
}


/* ====================================================
                 CONNECTION FUNCTIONS
   ==================================================== */

/*
    Matrix values:

       0  = No connection
       5  = Active connection, 5 ms
      -5  = Failed connection, originally 5 ms
*/

void setConnection(Network *net, int a, int b, int weight)
{
    net->matrix[a][b] = weight;
    net->matrix[b][a] = weight;
}


int selectPair(const Network *net, int *a, int *b)
{
    if (net->count < 2)
    {
        printf("[ERREUR] Deux appareils au minimum sont necessaires.\n");
        return 0;
    }

    displayDevices(net);

    *a = readInt("\nID de l'appareil source : ", 1, net->count) - 1;

    *b = readInt("ID de l'appareil destination : ",
                 1, net->count) - 1;

    if (*a == *b)
    {
        printf("[ERREUR] Selectionnez deux appareils differents.\n");
        return 0;
    }

    return 1;
}


void connectDevices(Network *net)
{
    int a;
    int b;
    int latency;

    title("AJOUT OU MODIFICATION D'UNE CONNEXION");

    if (!selectPair(net, &a, &b))
        return;

    latency = readInt("Latence en ms (1-999) : ",
                      1, MAX_LATENCY);

    setConnection(net, a, b, latency);

    printf("\n[SUCCES] Connexion enregistree.\n");

    printf("%s <--- %d ms ---> %s\n",
           net->devices[a].name,
           latency,
           net->devices[b].name);
}


void disconnectDevices(Network *net)
{
    int a;
    int b;

    title("SUPPRESSION D'UNE CONNEXION");

    if (!selectPair(net, &a, &b))
        return;

    if (net->matrix[a][b] == 0)
    {
        printf("[ERREUR] Cette connexion n'existe pas.\n");
        return;
    }

    setConnection(net, a, b, 0);

    printf("[SUCCES] Connexion supprimee.\n");
}


void displayConnections(const Network *net)
{
    int i;
    int j;
    int weight;
    int total = 0;

    printf("\nLISTE DES CONNEXIONS\n");
    line();

    for (i = 0; i < net->count; i++)
    {
        for (j = i + 1; j < net->count; j++)
        {
            weight = net->matrix[i][j];

            if (weight != 0)
            {
                printf("%s <-- %d ms --> %s",
                       net->devices[i].name,
                       abs(weight),
                       net->devices[j].name);

                if (weight < 0)
                    printf(" [CABLE EN PANNE]");

                else if (!net->devices[i].online ||
                         !net->devices[j].online)
                    printf(" [APPAREIL HORS LIGNE]");

                else
                    printf(" [ACTIVE]");

                printf("\n");

                total++;
            }
        }
    }

    printf("\nNombre total de connexions: %d\n", total);
}


void displayMatrix(const Network *net)
{
    int i;
    int j;

    title("MATRICE D'ADJACENCE PONDEREE");

    printf("     ");

    for (i = 0; i < net->count; i++)
    {
        printf("%5d", i + 1);
    }

    printf("\n\n");

    for (i = 0; i < net->count; i++)
    {
        printf("%5d", i + 1);

        for (j = 0; j < net->count; j++)
        {
            printf("%5d", net->matrix[i][j]);
        }

        printf("\n");
    }

    printf("\n0        : Aucune connexion\n");
    printf("Positif : Latence de connexion\n");
    printf("Negatif : Cable en panne\n");
}


void displayNetwork(const Network *net)
{
    title("INFORMATIONS DU RESEAU");

    printf("Nom du reseau : %s\n", net->name);
    printf("Appareils      : %d / %d\n",
           net->count, MAX_DEVICES);

    displayDevices(net);

    if (net->count > 0)
    {
        displayConnections(net);
        displayMatrix(net);
    }
}


/* ====================================================
               COMMON ALGORITHM FUNCTIONS
   ==================================================== */

/*
    Determines whether a connection can be used.
*/

int isAvailable(const Network *net, int a, int b)
{
    return net->devices[a].online &&
           net->devices[b].online &&
           net->matrix[a][b] > 0;
}


/*
    Reconstruct the path using the previous array.
*/

PathResult buildPath(const Network *net,
                     int source,
                     int destination,
                     const int previous[])
{
    PathResult result = {0};

    int reverse[MAX_DEVICES];

    int current = destination;
    int count = 0;
    int i;
    int a;
    int b;

    while (current != -1 && count < MAX_DEVICES)
    {
        reverse[count] = current;

        count++;

        if (current == source)
            break;

        current = previous[current];
    }

    if (count == 0 || reverse[count - 1] != source)
        return result;

    result.found = 1;
    result.length = count;

    /* Reverse the path */

    for (i = 0; i < count; i++)
    {
        result.path[i] = reverse[count - 1 - i];
    }

    /* Calculate total latency */

    for (i = 0; i < count - 1; i++)
    {
        a = result.path[i];
        b = result.path[i + 1];

        result.latency += net->matrix[a][b];
    }

    return result;
}


/* ====================================================
                BREADTH-FIRST SEARCH
   ==================================================== */

PathResult bfs(const Network *net,
               int source,
               int destination)
{
    int visited[MAX_DEVICES] = {0};

    int previous[MAX_DEVICES];

    int queue[MAX_DEVICES];

    int front = 0;
    int rear = 0;

    int current;
    int i;

    PathResult empty = {0};

    if (!net->devices[source].online ||
        !net->devices[destination].online)
    {
        return empty;
    }

    for (i = 0; i < net->count; i++)
    {
        previous[i] = -1;
    }

    /* Insert source into the queue */

    queue[rear] = source;
    rear++;

    visited[source] = 1;

    while (front < rear)
    {
        /* Remove first element from the queue */

        current = queue[front];
        front++;

        if (current == destination)
            break;

        /* Explore all neighbours */

        for (i = 0; i < net->count; i++)
        {
            if (isAvailable(net, current, i) &&
                !visited[i])
            {
                visited[i] = 1;

                previous[i] = current;

                queue[rear] = i;
                rear++;
            }
        }
    }

    if (!visited[destination])
        return empty;

    return buildPath(net, source, destination, previous);
}


/* ====================================================
                 DIJKSTRA ALGORITHM
   ==================================================== */

PathResult dijkstra(const Network *net,
                    int source,
                    int destination)
{
    int distance[MAX_DEVICES];

    int visited[MAX_DEVICES] = {0};

    int previous[MAX_DEVICES];

    int i;
    int j;

    int current;
    int minimum;
    int newDistance;

    PathResult empty = {0};

    if (!net->devices[source].online ||
        !net->devices[destination].online)
    {
        return empty;
    }

    /* Step 1: Initialisation */

    for (i = 0; i < net->count; i++)
    {
        distance[i] = INF;
        previous[i] = -1;
    }

    distance[source] = 0;

    /* Step 2: Explore the graph */

    for (i = 0; i < net->count; i++)
    {
        minimum = INF;
        current = -1;

        /* Find the closest unvisited device */

        for (j = 0; j < net->count; j++)
        {
            if (!visited[j] && distance[j] < minimum)
            {
                minimum = distance[j];
                current = j;
            }
        }

        /* No more reachable devices */

        if (current == -1)
            break;

        visited[current] = 1;

        if (current == destination)
            break;

        /* Step 3: Relax edges */

        for (j = 0; j < net->count; j++)
        {
            if (isAvailable(net, current, j) &&
                !visited[j])
            {
                newDistance = distance[current]
                            + net->matrix[current][j];

                if (newDistance < distance[j])
                {
                    distance[j] = newDistance;

                    previous[j] = current;
                }
            }
        }
    }

    if (distance[destination] == INF)
        return empty;

    return buildPath(net, source, destination, previous);
}


/* ====================================================
                 PATH DISPLAY FUNCTIONS
   ==================================================== */

void displayPath(const Network *net, PathResult result)
{
    int i;
    int a;
    int b;

    if (!result.found)
    {
        printf("\n[ECHEC] Aucun chemin disponible.\n");
        return;
    }

    printf("\n[SUCCES] Chemin trouve !\n\n");

    for (i = 0; i < result.length; i++)
    {
        printf("[%s]",
               net->devices[result.path[i]].name);

        if (i < result.length - 1)
        {
            a = result.path[i];
            b = result.path[i + 1];

            printf(" --%dms--> ", net->matrix[a][b]);
        }
    }

    printf("\n\n");

    printf("Nombre de sauts    : %d\n", result.length - 1);
    printf("Latence totale : %d ms\n", result.latency);
}


void compareAlgorithms(const Network *net,
                       int source,
                       int destination)
{
    PathResult resultBFS;
    PathResult resultDijkstra;

    int difference;
    double percentage;

    resultBFS = bfs(net, source, destination);

    resultDijkstra = dijkstra(net, source, destination);

    title("PARCOURS EN LARGEUR (BFS)");

    displayPath(net, resultBFS);

    title("DIJKSTRA");

    displayPath(net, resultDijkstra);

    if (!resultBFS.found || !resultDijkstra.found)
    {
        printf("\nComparaison impossible.\n");
        return;
    }

    difference = resultBFS.latency -
                 resultDijkstra.latency;

    percentage = difference * 100.0 /
                 resultBFS.latency;

    title("COMPARAISON DES ALGORITHMES");

    printf("%-15s %-10s %-10s\n",
           "Algorithme", "Sauts", "Latence");

    printf("--------------------------------------\n");

    printf("%-15s %-10d %d ms\n",
           "BFS",
           resultBFS.length - 1,
           resultBFS.latency);

    printf("%-15s %-10d %d ms\n",
           "Dijkstra",
           resultDijkstra.length - 1,
           resultDijkstra.latency);

    printf("\nLatence economisee     : %d ms\n", difference);

    printf("Reduction de latence : %.2f%%\n", percentage);

    if (difference > 0)
    {
        printf("\nDijkstra a trouve un chemin de latence inferieure.\n");
    }
    else
    {
        printf("\nLes deux chemins ont la meme latence.\n");
    }
}


/* ====================================================
                 NETWORK DIAGNOSIS
   ==================================================== */

void healthBar(double percentage)
{
    int i;
    int filled = (int)(percentage / 5);

    printf("[");

    for (i = 0; i < 20; i++)
    {
        if (i < filled)
            printf("#");
        else
            printf("-");
    }

    printf("] %.1f%%\n", percentage);
}


void diagnoseNetwork(const Network *net)
{
    int i;
    int j;

    int online = 0;
    int broken = 0;
    int reachable = 0;

    int reference;

    double health;

    PathResult result;

    title("DIAGNOSTIC AUTOMATIQUE DU RESEAU");

    if (net->count < 2)
    {
        printf("Deux appareils au minimum sont necessaires.\n");
        return;
    }

    displayDevices(net);

    reference = readInt("\nSelectionnez l'ID de l'appareil de reference : ",
                        1, net->count) - 1;

    printf("\nAnalyse du reseau virtuel...\n\n");

    line();

    printf("Reseau          : %s\n", net->name);

    printf("Appareil de reference : %s\n",
           net->devices[reference].name);

    line();

    printf("\nDIAGNOSTIC DES APPAREILS\n\n");

    for (i = 0; i < net->count; i++)
    {
        if (net->devices[i].online)
            online++;

        if (!net->devices[i].online)
        {
            printf("[HORS LIGNE]     %s\n",
                   net->devices[i].name);
        }
        else if (i == reference)
        {
            printf("[REFERENCE]   %s\n",
                   net->devices[i].name);
        }
        else
        {
            result = bfs(net, reference, i);

            if (result.found)
            {
                reachable++;

                printf("[ACCESSIBLE]   %s\n",
                       net->devices[i].name);
            }
            else
            {
                printf("[INACCESSIBLE] %s\n",
                       net->devices[i].name);
            }
        }
    }

    printf("\nDIAGNOSTIC DES CABLES\n\n");

    for (i = 0; i < net->count; i++)
    {
        for (j = i + 1; j < net->count; j++)
        {
            if (net->matrix[i][j] < 0)
            {
                broken++;

                printf("[ECHEC] %s <--> %s\n",
                       net->devices[i].name,
                       net->devices[j].name);
            }
        }
    }

    if (broken == 0)
        printf("[OK] Aucun cable en panne.\n");

    health = reachable * 100.0 / (net->count - 1);

    title("RAPPORT DE DIAGNOSTIC");

    printf("Nombre total d'appareils      : %d\n", net->count);

    printf("Appareils en ligne     : %d\n", online);

    printf("Appareils hors ligne    : %d\n",
           net->count - online);

    printf("Cables en panne      : %d\n", broken);

    printf("Appareils accessibles  : %d / %d\n",
           reachable, net->count - 1);

    printf("\nTaux de connectivite:\n");

    healthBar(health);

    printf("\nEtat global: ");

    if (health == 100.0 && broken == 0)
        printf("BON ETAT\n");

    else if (health >= 75.0)
        printf("AVERTISSEMENT\n");

    else if (health >= 50.0)
        printf("DEGRADE\n");

    else
        printf("CRITIQUE\n");

    printf("\nRECOMMANDATIONS\n");

    if (online < net->count)
        printf("- Reactiver les appareils hors ligne.\n");

    if (broken > 0)
        printf("- Restaurer les cables en panne.\n");

    if (!net->devices[reference].online)
        printf("- Reactiver d'abord l'appareil de reference.\n");

    else if (reachable < net->count - 1)
        printf("- Verifier les parties deconnectees du graphe.\n");

    if (health == 100.0 && broken == 0)
        printf("- Aucun probleme de connectivite detecte.\n");

    line();
}


/* ====================================================
                  FAILURE SIMULATION
   ==================================================== */

void changeDeviceStatus(Network *net, int status)
{
    int id;

    if (net->count == 0)
    {
        printf("Aucun appareil disponible.\n");
        return;
    }

    displayDevices(net);

    id = readInt("\nSelectionnez l'ID de l'appareil : ",
                 1, net->count) - 1;

    net->devices[id].online = status;

    printf("\n%s est maintenant %s.\n",
           net->devices[id].name,
           status ? "EN LIGNE" : "HORS LIGNE");
}


void changeCableStatus(Network *net, int status)
{
    int a;
    int b;
    int weight;

    if (!selectPair(net, &a, &b))
        return;

    weight = net->matrix[a][b];

    if (weight == 0)
    {
        printf("[ERREUR] Ce cable n'existe pas.\n");
        return;
    }

    if (status == 0)
    {
        setConnection(net, a, b, -abs(weight));

        printf("\nPanne de cable simulee.\n");
    }
    else
    {
        setConnection(net, a, b, abs(weight));

        printf("\nCable restaure avec succes.\n");
    }
}


void restoreNetwork(Network *net)
{
    int i;
    int j;

    for (i = 0; i < net->count; i++)
    {
        net->devices[i].online = 1;

        for (j = 0; j < net->count; j++)
        {
            net->matrix[i][j] =
                abs(net->matrix[i][j]);
        }
    }

    printf("\n[SUCCES] Toutes les pannes simulees ont ete corrigees.\n");

    printf("Les connexions supprimees ne sont pas recreees.\n");
}


/* ====================================================
                    FILE MANAGEMENT
   ==================================================== */

void saveNetwork(const Network *net)
{
    FILE *file;

    int i;
    int j;
    int failed;

    file = fopen(SAVE_FILE, "w");

    if (file == NULL)
    {
        printf("[ERREUR] Impossible de creer le fichier de sauvegarde.\n");
        return;
    }

    fprintf(file, "%s\n", net->name);

    fprintf(file, "%d\n", net->count);

    for (i = 0; i < net->count; i++)
    {
        fprintf(file, "%s %d %d\n",
                net->devices[i].name,
                net->devices[i].type,
                net->devices[i].online);
    }

    for (i = 0; i < net->count; i++)
    {
        for (j = 0; j < net->count; j++)
        {
            fprintf(file, "%d ", net->matrix[i][j]);
        }

        fprintf(file, "\n");
    }

    failed = ferror(file);

    if (fclose(file) != 0)
        failed = 1;

    if (failed)
        printf("[ERREUR] Erreur lors de la sauvegarde.\n");

    else
        printf("\n[SUCCES] Reseau sauvegarde dans %s.\n",
               SAVE_FILE);
}


/*
    Read a bounded integer from the save file.
*/

int readFileInt(FILE *file, int *value, int min, int max)
{
    char token[32];
    char *end;
    long number;

    if (fscanf(file, "%31s", token) != 1)
        return 0;

    errno = 0;

    number = strtol(token, &end, 10);

    if (end == token || *end != '\0' ||
        errno == ERANGE ||
        number < min || number > max)
    {
        return 0;
    }

    *value = (int)number;

    return 1;
}


int validFileName(const char *name)
{
    int i;

    if (name[0] == '\0')
        return 0;

    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)name[i]) &&
            name[i] != '_' &&
            name[i] != '-')
        {
            return 0;
        }
    }

    return 1;
}


int readNetworkFile(FILE *file, Network *temp)
{
    int i;
    int j;
    int count;

    initializeNetwork(temp);

    if (fscanf(file, "%29s", temp->name) != 1)
        return 0;

    if (!validFileName(temp->name))
        return 0;

    if (!readFileInt(file, &count, 0, MAX_DEVICES))
        return 0;

    for (i = 0; i < count; i++)
    {
        Device device;

        if (fscanf(file, "%29s", device.name) != 1)
            return 0;

        if (!validFileName(device.name))
            return 0;

        if (nameExists(temp, device.name))
            return 0;

        if (!readFileInt(file, &device.type, 1, 5))
            return 0;

        if (!readFileInt(file, &device.online, 0, 1))
            return 0;

        temp->devices[i] = device;

        temp->count++;
    }

    for (i = 0; i < count; i++)
    {
        for (j = 0; j < count; j++)
        {
            if (!readFileInt(file,
                             &temp->matrix[i][j],
                             -MAX_LATENCY,
                             MAX_LATENCY))
            {
                return 0;
            }
        }
    }

    /* Validate the undirected graph */

    for (i = 0; i < count; i++)
    {
        if (temp->matrix[i][i] != 0)
            return 0;

        for (j = 0; j < count; j++)
        {
            if (temp->matrix[i][j] !=
                temp->matrix[j][i])
            {
                return 0;
            }
        }
    }

    return 1;
}


void loadNetwork(Network *net)
{
    FILE *file;

    Network temp;

    int success;

    file = fopen(SAVE_FILE, "r");

    if (file == NULL)
    {
        printf("[ERREUR] Fichier de sauvegarde introuvable.\n");
        return;
    }

    success = readNetworkFile(file, &temp);

    fclose(file);

    if (!success)
    {
        printf("[ERREUR] Fichier reseau invalide.\n");
        return;
    }

    *net = temp;

    printf("\n[SUCCES] Reseau charge avec succes.\n");

    printf("Nom du reseau: %s\n", net->name);
    printf("Appareils: %d\n", net->count);
}


/* ====================================================
                 DEMONSTRATION NETWORK
   ==================================================== */

void loadDemo(Network *net)
{
    initializeNetwork(net);

    strcpy(net->name, "UniversityLab");

    net->count = 7;

    net->devices[0] = (Device){"Router1", 1, 1};

    net->devices[1] = (Device){"SwitchA", 2, 1};

    net->devices[2] = (Device){"SwitchB", 2, 1};

    net->devices[3] = (Device){"SwitchC", 2, 1};

    net->devices[4] = (Device){"Server1", 4, 1};

    net->devices[5] = (Device){"PC1", 3, 1};

    net->devices[6] = (Device){"PC2", 3, 1};

    setConnection(net, 0, 1, 50);

    setConnection(net, 1, 4, 40);

    setConnection(net, 0, 2, 5);

    setConnection(net, 2, 3, 10);

    setConnection(net, 3, 4, 5);

    setConnection(net, 0, 5, 2);

    setConnection(net, 0, 6, 3);

    title("RESEAU DE DEMONSTRATION CHARGE");

    printf("Reseau: UniversityLab\n\n");

    printf("             PC1          PC2\n");
    printf("              |            |\n");
    printf("             2ms          3ms\n");
    printf("               \\          /\n");
    printf("                  Router1\n");
    printf("                 /       \\\n");
    printf("              50ms       5ms\n");
    printf("               /           \\\n");
    printf("           SwitchA       SwitchB\n");
    printf("              |              |\n");
    printf("             40ms           10ms\n");
    printf("              |              |\n");
    printf("              |          SwitchC\n");
    printf("               \\            /\n");
    printf("                \\        5ms\n");
    printf("                  Server1\n");

    printf("\nComparaison recommandee des algorithmes :\n");
    printf("Source      : Router1 (ID 1)\n");
    printf("Destination : Server1 (ID 5)\n");
}


/* ====================================================
                      SUBMENUS
   ==================================================== */

void deviceMenu(Network *net)
{
    int choice;

    do
    {
        title("GESTION DES APPAREILS");

        printf("[1] Ajouter un appareil\n");
        printf("[2] Supprimer un appareil\n");
        printf("[3] Afficher les appareils\n");

        printf("\n[0] Retour\n\n");

        choice = readInt("Votre choix : ", 0, 3);

        switch (choice)
        {
            case 1:
                addDevice(net);
                break;

            case 2:
                removeDevice(net);
                break;

            case 3:
                displayDevices(net);
                break;
        }

        if (choice != 0)
            pauseProgram();

    } while (choice != 0);
}


void connectionMenu(Network *net)
{
    int choice;

    do
    {
        title("GESTION DES CONNEXIONS");

        printf("[1] Ajouter ou modifier une connexion\n");
        printf("[2] Supprimer une connexion\n");
        printf("[3] Afficher les connexions\n");
        printf("[4] Afficher la matrice d'adjacence\n");

        printf("\n[0] Retour\n\n");

        choice = readInt("Votre choix : ", 0, 4);

        switch (choice)
        {
            case 1:
                connectDevices(net);
                break;

            case 2:
                disconnectDevices(net);
                break;

            case 3:
                displayConnections(net);
                break;

            case 4:
                displayMatrix(net);
                break;
        }

        if (choice != 0)
            pauseProgram();

    } while (choice != 0);
}


void pathMenu(const Network *net)
{
    int choice;
    int source;
    int destination;

    PathResult result;

    do
    {
        title("CENTRE DE RECHERCHE DE CHEMINS");

        printf("[1] Tester la connectivite\n");
        printf("[2] Chemin avec le moins de sauts (BFS)\n");
        printf("[3] Chemin de latence minimale (Dijkstra)\n");
        printf("[4] Comparer les deux algorithmes\n");

        printf("\n[0] Retour\n\n");

        choice = readInt("Votre choix : ", 0, 4);

        if (choice == 0)
            return;

        if (!selectPair(net, &source, &destination))
        {
            pauseProgram();
            continue;
        }

        switch (choice)
        {
            case 1:

                result = bfs(net, source, destination);

                if (result.found)
                    printf("\n[SUCCES] Les appareils sont connectes.\n");

                else
                    printf("\n[ECHEC] Les appareils sont deconnectes.\n");

                break;

            case 2:

                title("PARCOURS EN LARGEUR (BFS)");

                result = bfs(net, source, destination);

                displayPath(net, result);

                break;

            case 3:

                title("ALGORITHME DE DIJKSTRA");

                result = dijkstra(net, source, destination);

                displayPath(net, result);

                break;

            case 4:

                compareAlgorithms(net, source, destination);

                break;
        }

        pauseProgram();

    } while (choice != 0);
}


void failureMenu(Network *net)
{
    int choice;

    do
    {
        title("SIMULATION DE PANNES ET REPARATION");

        printf("[1] Desactiver un appareil\n");
        printf("[2] Reactiver un appareil\n");

        printf("[3] Simuler une panne de cable\n");
        printf("[4] Restaurer un cable\n");

        printf("[5] Restaurer tout le reseau\n");

        printf("\n[0] Retour\n\n");

        choice = readInt("Votre choix : ", 0, 5);

        switch (choice)
        {
            case 1:
                changeDeviceStatus(net, 0);
                break;

            case 2:
                changeDeviceStatus(net, 1);
                break;

            case 3:
                changeCableStatus(net, 0);
                break;

            case 4:
                changeCableStatus(net, 1);
                break;

            case 5:
                restoreNetwork(net);
                break;
        }

        if (choice != 0)
            pauseProgram();

    } while (choice != 0);
}


/* ====================================================
                   MAIN FUNCTION
   ==================================================== */

int main(void)
{
    Network network;

    int choice;

    initializeNetwork(&network);

    do
    {
        logo();

        printf("Reseau actuel : %s\n", network.name);

        printf("Appareils         : %d / %d\n",
               network.count, MAX_DEVICES);

        line();

        printf("\n GESTION DU RESEAU\n\n");

        printf("  [1]  Creer un nouveau reseau\n");
        printf("  [2]  Gerer les appareils\n");
        printf("  [3]  Gerer les connexions\n");
        printf("  [4]  Afficher le reseau\n");

        printf("\n ANALYSE DU RESEAU\n\n");

        printf("  [5]  Centre de recherche de chemins\n");
        printf("  [6]  Lancer un diagnostic du reseau\n");

        printf("\n SIMULATION\n\n");

        printf("  [7]  Simulation de pannes et reparation\n");
        printf("  [8]  Charger le reseau de demonstration\n");

        printf("\n GESTION DES FICHIERS\n\n");

        printf("  [9]  Sauvegarder le reseau\n");
        printf("  [10] Charger un reseau sauvegarde\n");

        printf("\n  [0]  Quitter\n\n");

        line();

        choice = readInt("Entrez votre choix : ", 0, 10);

        switch (choice)
        {
            case 1:

                createNetwork(&network);

                break;

            case 2:

                deviceMenu(&network);

                break;

            case 3:

                connectionMenu(&network);

                break;

            case 4:

                displayNetwork(&network);

                break;

            case 5:

                pathMenu(&network);

                break;

            case 6:

                diagnoseNetwork(&network);

                break;

            case 7:

                failureMenu(&network);

                break;

            case 8:

                loadDemo(&network);

                break;

            case 9:

                saveNetwork(&network);

                break;

            case 10:

                loadNetwork(&network);

                break;

            case 0:

                printf("\nMerci d'avoir utilise NetRescue !\n");

                break;
        }

        if (choice == 1 ||
            choice == 4 ||
            choice == 6 ||
            choice == 8 ||
            choice == 9 ||
            choice == 10)
        {
            pauseProgram();
        }

    } while (choice != 0);

    return 0;
}
