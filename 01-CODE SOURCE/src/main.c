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

#include "types.h"
#include "ui.h"
#include "network.h"
#include "diagnostics.h"
#include "storage.h"
#include "menus.h"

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
