#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include "types.h"

/* Diagnostics */
void healthBar(double percentage);
void diagnoseNetwork(const Network *net);

/* Failure simulation & repair */
void changeDeviceStatus(Network *net, int status);
void changeCableStatus(Network *net, int status);
void restoreNetwork(Network *net);

#endif
