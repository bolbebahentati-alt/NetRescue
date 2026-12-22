#ifndef NETWORK_H
#define NETWORK_H

#include "types.h"

/* Network & device management */
void initializeNetwork(Network *net);
const char *getType(int type);
int nameExists(const Network *net, const char *name);
void createNetwork(Network *net);
void displayDevices(const Network *net);
void addDevice(Network *net);
void removeDevice(Network *net);

/* Connection management */
void setConnection(Network *net, int a, int b, int weight);
int selectPair(const Network *net, int *a, int *b);
void connectDevices(Network *net);
void disconnectDevices(Network *net);
void displayConnections(const Network *net);
void displayMatrix(const Network *net);
void displayNetwork(const Network *net);

#endif
