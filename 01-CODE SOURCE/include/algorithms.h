#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "types.h"

int isAvailable(const Network *net, int a, int b);
PathResult buildPath(const Network *net,
                     int source,
                     int destination,
                     const int previous[]);
PathResult bfs(const Network *net, int source, int destination);
PathResult dijkstra(const Network *net, int source, int destination);
void displayPath(const Network *net, PathResult result);
void compareAlgorithms(const Network *net, int source, int destination);

#endif
