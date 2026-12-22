#include <stdio.h>
#include <stdlib.h>

#include "diagnostics.h"
#include "algorithms.h"
#include "network.h"
#include "ui.h"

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
