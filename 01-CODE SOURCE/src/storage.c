#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include "storage.h"
#include "network.h"
#include "ui.h"

/* ====================================================
                    FILE MANAGEMENT
   ==================================================== */

int writeNetworkFile(const Network *net, const char *filename)
{
    FILE *file;
    int i;
    int j;
    int failed;

    file = fopen(filename, "w");

    if (file == NULL)
        return 0;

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
            fprintf(file, "%d ", net->matrix[i][j]);

        fprintf(file, "\n");
    }

    failed = ferror(file);

    if (fclose(file) != 0)
        failed = 1;

    return !failed;
}


void saveNetwork(const Network *net)
{
    if (!writeNetworkFile(net, SAVE_FILE))
        printf("[ERREUR] Erreur lors de la sauvegarde dans %s.\n",
               SAVE_FILE);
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
