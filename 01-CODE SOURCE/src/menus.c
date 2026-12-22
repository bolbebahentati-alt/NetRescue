#include <stdio.h>

#include "menus.h"
#include "network.h"
#include "algorithms.h"
#include "diagnostics.h"
#include "ui.h"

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
        printf("[6] Plan de reparation recommande (guide)\n");

        printf("\n[0] Retour\n\n");

        choice = readInt("Votre choix : ", 0, 6);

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

            case 6:
                smartRestore(net);
                break;
        }

        if (choice != 0)
            pauseProgram();

    } while (choice != 0);
}
