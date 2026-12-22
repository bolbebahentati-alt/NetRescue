#ifndef TYPES_H
#define TYPES_H

/* ====================================================
                    CONSTANTS
   ==================================================== */

#define MAX_DEVICES 20
#define MAX_NAME 30
#define MAX_LATENCY 999
#define INF 1000000
#define SAVE_FILE "network.txt"

/* ====================================================
                    STRUCTURES
   ==================================================== */

typedef struct
{
    char name[MAX_NAME];
    int type;
    int online;

} Device;

typedef struct
{
    char name[MAX_NAME];
    Device devices[MAX_DEVICES];
    int matrix[MAX_DEVICES][MAX_DEVICES];
    int count;

} Network;

typedef struct
{
    int path[MAX_DEVICES];
    int length;
    int latency;
    int found;

} PathResult;

#endif
