#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "network.h"
#include "ui.h"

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
