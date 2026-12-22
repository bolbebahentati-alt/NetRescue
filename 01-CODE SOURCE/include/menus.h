#ifndef MENUS_H
#define MENUS_H

#include "types.h"

void deviceMenu(Network *net);
void connectionMenu(Network *net);
void pathMenu(const Network *net);
void failureMenu(Network *net);

#endif
