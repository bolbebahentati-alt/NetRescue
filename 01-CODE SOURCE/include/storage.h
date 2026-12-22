#ifndef STORAGE_H
#define STORAGE_H

#include <stdio.h>
#include "types.h"

/* Persistence */
int writeNetworkFile(const Network *net, const char *filename);
void saveNetwork(const Network *net);
int readFileInt(FILE *file, int *value, int min, int max);
int validFileName(const char *name);
int readNetworkFile(FILE *file, Network *temp);
void loadNetwork(Network *net);

/* Demonstration network */
void loadDemo(Network *net);

#endif
