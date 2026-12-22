#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include "types.h"

#define MAX_REPAIRS (MAX_DEVICES + (MAX_DEVICES * (MAX_DEVICES - 1)) / 2)

typedef struct
{
    int isCable;      /* 0 = appareil hors ligne, 1 = cable en panne */
    int a;            /* ID interne appareil (ou source du cable) */
    int b;            /* -1 pour un appareil, destination pour un cable */
    int gain;         /* appareils supplementaires reconnectes */
    double newHealth; /* taux de connectivite (%) apres reparation */

} RepairOption;

/* Diagnostics */
void healthBar(double percentage);
int countReachable(const Network *net, int reference);
void diagnoseNetwork(const Network *net);

/* Failure simulation & repair */
void changeDeviceStatus(Network *net, int status);
void changeCableStatus(Network *net, int status);
void restoreNetwork(Network *net);

/* Smart / guided recovery */
int buildRepairPlan(const Network *net,
                    int reference,
                    RepairOption options[],
                    int maxOptions);
void applyRepair(Network *net, RepairOption option);
void smartRestore(Network *net);

#endif
