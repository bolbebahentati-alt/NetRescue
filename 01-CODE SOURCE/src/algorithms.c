#include <stdio.h>

#include "algorithms.h"
#include "ui.h"

/* ====================================================
               COMMON ALGORITHM FUNCTIONS
   ==================================================== */

/*
    Determines whether a connection can be used.
*/

int isAvailable(const Network *net, int a, int b)
{
    return net->devices[a].online &&
           net->devices[b].online &&
           net->matrix[a][b] > 0;
}


/*
    Reconstruct the path using the previous array.
*/

PathResult buildPath(const Network *net,
                     int source,
                     int destination,
                     const int previous[])
{
    PathResult result = {0};

    int reverse[MAX_DEVICES];

    int current = destination;
    int count = 0;
    int i;
    int a;
    int b;

    while (current != -1 && count < MAX_DEVICES)
    {
        reverse[count] = current;

        count++;

        if (current == source)
            break;

        current = previous[current];
    }

    if (count == 0 || reverse[count - 1] != source)
        return result;

    result.found = 1;
    result.length = count;

    /* Reverse the path */

    for (i = 0; i < count; i++)
    {
        result.path[i] = reverse[count - 1 - i];
    }

    /* Calculate total latency */

    for (i = 0; i < count - 1; i++)
    {
        a = result.path[i];
        b = result.path[i + 1];

        result.latency += net->matrix[a][b];
    }

    return result;
}


/* ====================================================
                BREADTH-FIRST SEARCH
   ==================================================== */

PathResult bfs(const Network *net,
               int source,
               int destination)
{
    int visited[MAX_DEVICES] = {0};

    int previous[MAX_DEVICES];

    int queue[MAX_DEVICES];

    int front = 0;
    int rear = 0;

    int current;
    int i;

    PathResult empty = {0};

    if (!net->devices[source].online ||
        !net->devices[destination].online)
    {
        return empty;
    }

    for (i = 0; i < net->count; i++)
    {
        previous[i] = -1;
    }

    /* Insert source into the queue */

    queue[rear] = source;
    rear++;

    visited[source] = 1;

    while (front < rear)
    {
        /* Remove first element from the queue */

        current = queue[front];
        front++;

        if (current == destination)
            break;

        /* Explore all neighbours */

        for (i = 0; i < net->count; i++)
        {
            if (isAvailable(net, current, i) &&
                !visited[i])
            {
                visited[i] = 1;

                previous[i] = current;

                queue[rear] = i;
                rear++;
            }
        }
    }

    if (!visited[destination])
        return empty;

    return buildPath(net, source, destination, previous);
}


/* ====================================================
                 DIJKSTRA ALGORITHM
   ==================================================== */

PathResult dijkstra(const Network *net,
                    int source,
                    int destination)
{
    int distance[MAX_DEVICES];

    int visited[MAX_DEVICES] = {0};

    int previous[MAX_DEVICES];

    int i;
    int j;

    int current;
    int minimum;
    int newDistance;

    PathResult empty = {0};

    if (!net->devices[source].online ||
        !net->devices[destination].online)
    {
        return empty;
    }

    /* Step 1: Initialisation */

    for (i = 0; i < net->count; i++)
    {
        distance[i] = INF;
        previous[i] = -1;
    }

    distance[source] = 0;

    /* Step 2: Explore the graph */

    for (i = 0; i < net->count; i++)
    {
        minimum = INF;
        current = -1;

        /* Find the closest unvisited device */

        for (j = 0; j < net->count; j++)
        {
            if (!visited[j] && distance[j] < minimum)
            {
                minimum = distance[j];
                current = j;
            }
        }

        /* No more reachable devices */

        if (current == -1)
            break;

        visited[current] = 1;

        if (current == destination)
            break;

        /* Step 3: Relax edges */

        for (j = 0; j < net->count; j++)
        {
            if (isAvailable(net, current, j) &&
                !visited[j])
            {
                newDistance = distance[current]
                            + net->matrix[current][j];

                if (newDistance < distance[j])
                {
                    distance[j] = newDistance;

                    previous[j] = current;
                }
            }
        }
    }

    if (distance[destination] == INF)
        return empty;

    return buildPath(net, source, destination, previous);
}


/* ====================================================
                 PATH DISPLAY FUNCTIONS
   ==================================================== */

void displayPath(const Network *net, PathResult result)
{
    int i;
    int a;
    int b;

    if (!result.found)
    {
        printf("\n[ECHEC] Aucun chemin disponible.\n");
        return;
    }

    printf("\n[SUCCES] Chemin trouve !\n\n");

    for (i = 0; i < result.length; i++)
    {
        printf("[%s]",
               net->devices[result.path[i]].name);

        if (i < result.length - 1)
        {
            a = result.path[i];
            b = result.path[i + 1];

            printf(" --%dms--> ", net->matrix[a][b]);
        }
    }

    printf("\n\n");

    printf("Nombre de sauts    : %d\n", result.length - 1);
    printf("Latence totale : %d ms\n", result.latency);
}


void compareAlgorithms(const Network *net,
                       int source,
                       int destination)
{
    PathResult resultBFS;
    PathResult resultDijkstra;

    int difference;
    double percentage;

    resultBFS = bfs(net, source, destination);

    resultDijkstra = dijkstra(net, source, destination);

    title("PARCOURS EN LARGEUR (BFS)");

    displayPath(net, resultBFS);

    title("DIJKSTRA");

    displayPath(net, resultDijkstra);

    if (!resultBFS.found || !resultDijkstra.found)
    {
        printf("\nComparaison impossible.\n");
        return;
    }

    difference = resultBFS.latency -
                 resultDijkstra.latency;

    percentage = difference * 100.0 /
                 resultBFS.latency;

    title("COMPARAISON DES ALGORITHMES");

    printf("%-15s %-10s %-10s\n",
           "Algorithme", "Sauts", "Latence");

    printf("--------------------------------------\n");

    printf("%-15s %-10d %d ms\n",
           "BFS",
           resultBFS.length - 1,
           resultBFS.latency);

    printf("%-15s %-10d %d ms\n",
           "Dijkstra",
           resultDijkstra.length - 1,
           resultDijkstra.latency);

    printf("\nLatence economisee     : %d ms\n", difference);

    printf("Reduction de latence : %.2f%%\n", percentage);

    if (difference > 0)
    {
        printf("\nDijkstra a trouve un chemin de latence inferieure.\n");
    }
    else
    {
        printf("\nLes deux chemins ont la meme latence.\n");
    }
}
