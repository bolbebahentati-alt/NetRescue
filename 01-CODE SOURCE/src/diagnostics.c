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


/* ====================================================
              SMART / GUIDED RECOVERY
   ==================================================== */

int countReachable(const Network *net, int reference)
{
    int i;
    int reachable = 0;

    if (reference < 0 || reference >= net->count)
        return 0;

    if (!net->devices[reference].online)
        return 0;

    for (i = 0; i < net->count; i++)
    {
        if (i == reference)
            continue;

        if (bfs(net, reference, i).found)
            reachable++;
    }

    return reachable;
}


void applyRepair(Network *net, RepairOption option)
{
    if (!option.isCable)
    {
        if (option.a >= 0 && option.a < net->count)
            net->devices[option.a].online = 1;
    }
    else
    {
        if (option.a >= 0 && option.a < net->count &&
            option.b >= 0 && option.b < net->count)
        {
            setConnection(net, option.a, option.b,
                          abs(net->matrix[option.a][option.b]));
        }
    }
}


static int compareRepairOptions(const Network *net,
                                int reference,
                                RepairOption left,
                                RepairOption right)
{
    int leftIsRef;
    int rightIsRef;

    if (left.gain != right.gain)
        return right.gain - left.gain;

    leftIsRef = (!left.isCable && left.a == reference);
    rightIsRef = (!right.isCable && right.a == reference);

    if (leftIsRef != rightIsRef)
        return rightIsRef - leftIsRef;

    if (left.isCable != right.isCable)
        return left.isCable - right.isCable;

    if (left.isCable && right.isCable)
    {
        return abs(net->matrix[left.a][left.b]) -
               abs(net->matrix[right.a][right.b]);
    }

    return 0;
}


int buildRepairPlan(const Network *net,
                    int reference,
                    RepairOption options[],
                    int maxOptions)
{
    int i;
    int j;
    int before;
    int after;
    int count = 0;
    Network temp;
    RepairOption key;

    if (net->count < 2 || reference < 0 || reference >= net->count)
        return 0;

    before = countReachable(net, reference);

    /* 1. Evaluer chaque appareil hors ligne */
    for (i = 0; i < net->count && count < maxOptions; i++)
    {
        if (net->devices[i].online)
            continue;

        temp = *net;
        temp.devices[i].online = 1;

        after = countReachable(&temp, reference);

        options[count].isCable = 0;
        options[count].a = i;
        options[count].b = -1;
        options[count].gain = after - before;
        options[count].newHealth =
            after * 100.0 / (net->count - 1);
        count++;
    }

    /* 2. Evaluer chaque cable en panne */
    for (i = 0; i < net->count; i++)
    {
        for (j = i + 1; j < net->count && count < maxOptions; j++)
        {
            if (net->matrix[i][j] >= 0)
                continue;

            temp = *net;
            setConnection(&temp, i, j, abs(temp.matrix[i][j]));

            after = countReachable(&temp, reference);

            options[count].isCable = 1;
            options[count].a = i;
            options[count].b = j;
            options[count].gain = after - before;
            options[count].newHealth =
                after * 100.0 / (net->count - 1);
            count++;
        }
    }

    /* 3. Tri par impact decroissant (insertion sort) */
    for (i = 1; i < count; i++)
    {
        key = options[i];
        j = i - 1;

        while (j >= 0 &&
               compareRepairOptions(net, reference, options[j], key) > 0)
        {
            options[j + 1] = options[j];
            j--;
        }

        options[j + 1] = key;
    }

    return count;
}


void smartRestore(Network *net)
{
    RepairOption options[MAX_REPAIRS];
    RepairOption chosen;
    int reference;
    int count;
    int i;
    int before;
    int after;
    int choice;
    double beforeHealth;
    double afterHealth;

    if (net->count < 2)
    {
        printf("\n[ERREUR] Deux appareils au minimum sont necessaires.\n");
        return;
    }

    displayDevices(net);

    reference = readInt(
        "\nSelectionnez l'ID de l'appareil de reference : ",
        1, net->count) - 1;

    before = countReachable(net, reference);
    beforeHealth = before * 100.0 / (net->count - 1);

    count = buildRepairPlan(net, reference, options, MAX_REPAIRS);

    title("PLAN DE REPARATION RECOMMANDE");

    printf("Reference     : %s\n", net->devices[reference].name);
    printf("Etat actuel   : %d / %d accessibles (%.1f%%)\n\n",
           before, net->count - 1, beforeHealth);

    if (count == 0)
    {
        printf("[OK] Aucune panne detectee sur le reseau.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (!options[i].isCable)
        {
            printf("[%d] Reactiver %-12s -> +%d appareil(s)  (%.1f%% -> %.1f%%)",
                   i + 1,
                   net->devices[options[i].a].name,
                   options[i].gain,
                   beforeHealth,
                   options[i].newHealth);
        }
        else
        {
            printf("[%d] Cable %s - %s (%d ms) -> +%d appareil(s)  (%.1f%% -> %.1f%%)",
                   i + 1,
                   net->devices[options[i].a].name,
                   net->devices[options[i].b].name,
                   abs(net->matrix[options[i].a][options[i].b]),
                   options[i].gain,
                   beforeHealth,
                   options[i].newHealth);
        }

        if (i == 0)
            printf("  [PRIORITE #1]");

        printf("\n");
    }

    printf("\n[0] Annuler (ne rien reparer)\n\n");

    choice = readInt("Appliquer la reparation (1 = priorite #1) : ", 0, count);

    if (choice == 0)
    {
        printf("\nAucune modification appliquee.\n");
        return;
    }

    chosen = options[choice - 1];
    applyRepair(net, chosen);

    after = countReachable(net, reference);
    afterHealth = after * 100.0 / (net->count - 1);

    title("RESULTAT DE LA REPARATION");

    if (!chosen.isCable)
        printf("[SUCCES] %s reactive.\n", net->devices[chosen.a].name);
    else
        printf("[SUCCES] Cable %s - %s restaure.\n",
               net->devices[chosen.a].name,
               net->devices[chosen.b].name);

    printf("Avant : %d / %d accessibles (%.1f%%)\n",
           before, net->count - 1, beforeHealth);
    printf("Apres : %d / %d accessibles (%.1f%%)  [+%d appareil(s)]\n\n",
           after, net->count - 1, afterHealth, after - before);

    healthBar(afterHealth);
}

