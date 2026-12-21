/*
    ====================================================
                    NETRESCUE ANALYSER
            Network Simulation & Diagnostics
                       Version 1.0
    ====================================================

    Authors:
        Student 1: Your Name
        Student 2: Your Teammate

    Language: C99

    This application simulates a virtual network
    using a weighted undirected graph.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <errno.h>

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


/* ====================================================
                INTERFACE FUNCTIONS
   ==================================================== */

void line(void)
{
    printf("====================================================\n");
}


void title(const char *text)
{
    printf("\n");
    line();
    printf("  %s\n", text);
    line();
}


void logo(void)
{
    printf("\n");

    line();

    printf("                                                    \n");
    printf("              NETRESCUE ANALYSER                    \n");
    printf("                                                    \n");
    printf("        Network Simulation & Diagnostics            \n");
    printf("                   Version 1.0                      \n");
    printf("                                                    \n");

    line();
}


/* ====================================================
                  INPUT VALIDATION
   ==================================================== */

/*
    Reads a complete line.

    If the input is too long, the remaining
    characters are removed from the input buffer.
*/

int readLine(char *buffer, int size)
{
    int c;

    if (fgets(buffer, size, stdin) == NULL)
        exit(0);

    if (strchr(buffer, '\n') == NULL)
    {
        c = getchar();

        if (c != '\n' && c != EOF)
        {
            while (c != '\n' && c != EOF)
                c = getchar();

            return 0;
        }
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    return 1;
}


/*
    Reads an integer between min and max.
*/

int readInt(const char *message, int min, int max)
{
    char buffer[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (!readLine(buffer, sizeof(buffer)))
        {
            printf("[ERROR] Input too long.\n");
            continue;
        }

        errno = 0;

        value = strtol(buffer, &end, 10);

        if (end == buffer)
        {
            printf("[ERROR] Please enter a number.\n");
            continue;
        }

        while (isspace((unsigned char)*end))
            end++;

        if (*end == '\0' &&
            errno != ERANGE &&
            value >= min &&
            value <= max)
        {
            return (int)value;
        }

        printf("[ERROR] Enter a number between %d and %d.\n",
               min, max);
    }
}


/*
    Names contain no spaces.
    This simplifies saving and loading files.
*/

void readName(const char *message, char *name)
{
    int valid;
    int i;

    while (1)
    {
        printf("%s", message);

        if (!readLine(name, MAX_NAME))
        {
            printf("[ERROR] Maximum %d characters.\n",
                   MAX_NAME - 1);
            continue;
        }

        valid = strlen(name) > 0;

        for (i = 0; name[i] != '\0'; i++)
        {
            if (!isalnum((unsigned char)name[i]) &&
                name[i] != '_' &&
                name[i] != '-')
            {
                valid = 0;
            }
        }

        if (valid)
            return;

        printf("[ERROR] Use letters, numbers, _ or - only.\n");
    }
}


void pauseProgram(void)
{
    char buffer[10];

    printf("\nPress ENTER to continue...");

    readLine(buffer, sizeof(buffer));
}


/* ====================================================
                  NETWORK FUNCTIONS
   ==================================================== */

void initializeNetwork(Network *net)
{
    *net = (Network){0};

    strcpy(net->name, "NewNetwork");
}


/*
    Translate device type numbers into names.
*/

const char *getType(int type)
{
    switch (type)
    {
        case 1:
            return "Router";

        case 2:
            return "Switch";

        case 3:
            return "Computer";

        case 4:
            return "Server";

        case 5:
            return "Printer";

        default:
            return "Unknown";
    }
}


int nameExists(const Network *net, const char *name)
{
    int i;

    for (i = 0; i < net->count; i++)
    {
        if (strcmp(net->devices[i].name, name) == 0)
            return 1;
    }

    return 0;
}


void createNetwork(Network *net)
{
    int choice;

    title("CREATE NEW NETWORK");

    if (net->count > 0)
    {
        printf("The current network will be replaced.\n");

        choice = readInt("Continue? (1=Yes, 0=No): ", 0, 1);

        if (choice == 0)
            return;
    }

    initializeNetwork(net);

    readName("Enter network name: ", net->name);

    printf("\n[SUCCESS] Network created successfully.\n");
}


void displayDevices(const Network *net)
{
    int i;

    printf("\n%-5s %-29s %-12s %-10s\n",
           "ID", "NAME", "TYPE", "STATUS");

    printf("------------------------------------------------------------\n");

    for (i = 0; i < net->count; i++)
    {
        printf("%-5d %-29s %-12s %-10s\n",
               i + 1,
               net->devices[i].name,
               getType(net->devices[i].type),
               net->devices[i].online ? "ONLINE" : "OFFLINE");
    }

    if (net->count == 0)
        printf("No devices available.\n");
}


void addDevice(Network *net)
{
    Device device;

    title("ADD DEVICE");

    if (net->count >= MAX_DEVICES)
    {
        printf("[ERROR] Maximum device capacity reached.\n");
        return;
    }

    printf("[1] Router\n");
    printf("[2] Switch\n");
    printf("[3] Computer\n");
    printf("[4] Server\n");
    printf("[5] Printer\n");

    device.type = readInt("\nSelect device type: ", 1, 5);

    readName("Enter device name: ", device.name);

    if (nameExists(net, device.name))
    {
        printf("[ERROR] Device name already exists.\n");
        return;
    }

    device.online = 1;

    net->devices[net->count] = device;

    net->count++;

    printf("\n[SUCCESS] Device added successfully.\n");
    printf("Device ID: %d\n", net->count);
}


void removeDevice(Network *net)
{
    int id;
    int i;
    int j;
    int oldCount;

    title("REMOVE DEVICE");

    if (net->count == 0)
    {
        printf("No devices available.\n");
        return;
    }

    displayDevices(net);

    id = readInt("\nDevice ID to remove: ", 1, net->count) - 1;

    oldCount = net->count;

    printf("\nRemoving %s...\n", net->devices[id].name);

    /* Shift devices to the left */

    for (i = id; i < oldCount - 1; i++)
    {
        net->devices[i] = net->devices[i + 1];
    }

    /* Shift matrix rows */

    for (i = id; i < oldCount - 1; i++)
    {
        for (j = 0; j < oldCount; j++)
        {
            net->matrix[i][j] = net->matrix[i + 1][j];
        }
    }

    /* Shift matrix columns */

    for (i = 0; i < oldCount - 1; i++)
    {
        for (j = id; j < oldCount - 1; j++)
        {
            net->matrix[i][j] = net->matrix[i][j + 1];
        }
    }

    net->count--;

    /* Clear unused row and column */

    for (i = 0; i < MAX_DEVICES; i++)
    {
        net->matrix[net->count][i] = 0;
        net->matrix[i][net->count] = 0;
    }

    printf("[SUCCESS] Device removed.\n");
    printf("Device IDs have been updated.\n");
}


/* ====================================================
                 CONNECTION FUNCTIONS
   ==================================================== */

/*
    Matrix values:

       0  = No connection
       5  = Active connection, 5 ms
      -5  = Failed connection, originally 5 ms
*/

void setConnection(Network *net, int a, int b, int weight)
{
    net->matrix[a][b] = weight;
    net->matrix[b][a] = weight;
}


int selectPair(const Network *net, int *a, int *b)
{
    if (net->count < 2)
    {
        printf("[ERROR] At least two devices are required.\n");
        return 0;
    }

    displayDevices(net);

    *a = readInt("\nSource device ID: ", 1, net->count) - 1;

    *b = readInt("Destination device ID: ",
                 1, net->count) - 1;

    if (*a == *b)
    {
        printf("[ERROR] Select two different devices.\n");
        return 0;
    }

    return 1;
}


void connectDevices(Network *net)
{
    int a;
    int b;
    int latency;

    title("ADD OR MODIFY CONNECTION");

    if (!selectPair(net, &a, &b))
        return;

    latency = readInt("Latency in ms (1-999): ",
                      1, MAX_LATENCY);

    setConnection(net, a, b, latency);

    printf("\n[SUCCESS] Connection saved.\n");

    printf("%s <--- %d ms ---> %s\n",
           net->devices[a].name,
           latency,
           net->devices[b].name);
}


void disconnectDevices(Network *net)
{
    int a;
    int b;

    title("REMOVE CONNECTION");

    if (!selectPair(net, &a, &b))
        return;

    if (net->matrix[a][b] == 0)
    {
        printf("[ERROR] Connection does not exist.\n");
        return;
    }

    setConnection(net, a, b, 0);

    printf("[SUCCESS] Connection removed.\n");
}


void displayConnections(const Network *net)
{
    int i;
    int j;
    int weight;
    int total = 0;

    printf("\nCONNECTION LIST\n");
    line();

    for (i = 0; i < net->count; i++)
    {
        for (j = i + 1; j < net->count; j++)
        {
            weight = net->matrix[i][j];

            if (weight != 0)
            {
                printf("%s <-- %d ms --> %s",
                       net->devices[i].name,
                       abs(weight),
                       net->devices[j].name);

                if (weight < 0)
                    printf(" [FAILED CABLE]");

                else if (!net->devices[i].online ||
                         !net->devices[j].online)
                    printf(" [DEVICE OFFLINE]");

                else
                    printf(" [ACTIVE]");

                printf("\n");

                total++;
            }
        }
    }

    printf("\nTotal installed connections: %d\n", total);
}


void displayMatrix(const Network *net)
{
    int i;
    int j;

    title("WEIGHTED ADJACENCY MATRIX");

    printf("     ");

    for (i = 0; i < net->count; i++)
    {
        printf("%5d", i + 1);
    }

    printf("\n\n");

    for (i = 0; i < net->count; i++)
    {
        printf("%5d", i + 1);

        for (j = 0; j < net->count; j++)
        {
            printf("%5d", net->matrix[i][j]);
        }

        printf("\n");
    }

    printf("\n0        : No connection\n");
    printf("Positive : Connection latency\n");
    printf("Negative : Failed cable\n");
}


void displayNetwork(const Network *net)
{
    title("NETWORK INFORMATION");

    printf("Network name : %s\n", net->name);
    printf("Devices      : %d / %d\n",
           net->count, MAX_DEVICES);

    displayDevices(net);

    if (net->count > 0)
    {
        displayConnections(net);
        displayMatrix(net);
    }
}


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
        printf("\n[FAILED] No available path.\n");
        return;
    }

    printf("\n[SUCCESS] Path found!\n\n");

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

    printf("Total hops    : %d\n", result.length - 1);
    printf("Total latency : %d ms\n", result.latency);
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

    title("BREADTH-FIRST SEARCH");

    displayPath(net, resultBFS);

    title("DIJKSTRA");

    displayPath(net, resultDijkstra);

    if (!resultBFS.found || !resultDijkstra.found)
    {
        printf("\nComparison unavailable.\n");
        return;
    }

    difference = resultBFS.latency -
                 resultDijkstra.latency;

    percentage = difference * 100.0 /
                 resultBFS.latency;

    title("ALGORITHM COMPARISON");

    printf("%-15s %-10s %-10s\n",
           "Algorithm", "Hops", "Latency");

    printf("--------------------------------------\n");

    printf("%-15s %-10d %d ms\n",
           "BFS",
           resultBFS.length - 1,
           resultBFS.latency);

    printf("%-15s %-10d %d ms\n",
           "Dijkstra",
           resultDijkstra.length - 1,
           resultDijkstra.latency);

    printf("\nLatency saved     : %d ms\n", difference);

    printf("Latency reduction : %.2f%%\n", percentage);

    if (difference > 0)
    {
        printf("\nDijkstra found a lower-latency path.\n");
    }
    else
    {
        printf("\nBoth paths have equal latency.\n");
    }
}


/* ====================================================
                 NETWORK DIAGNOSIS
   ==================================================== */

void healthBar(double percentage)
{
    int i;
    int filled = (int)(percentage / 5);

    printf("[");

    for (i = 0; i < 20; i++)
    {
        if (i < filled)
            printf("#");
        else
            printf("-");
    }

    printf("] %.1f%%\n", percentage);
}


void diagnoseNetwork(const Network *net)
{
    int i;
    int j;

    int online = 0;
    int broken = 0;
    int reachable = 0;

    int reference;

    double health;

    PathResult result;

    title("AUTOMATIC NETWORK DIAGNOSIS");

    if (net->count < 2)
    {
        printf("At least two devices are required.\n");
        return;
    }

    displayDevices(net);

    reference = readInt("\nSelect reference device ID: ",
                        1, net->count) - 1;

    printf("\nAnalysing virtual network...\n\n");

    line();

    printf("Network          : %s\n", net->name);

    printf("Reference device : %s\n",
           net->devices[reference].name);

    line();

    printf("\nDEVICE DIAGNOSIS\n\n");

    for (i = 0; i < net->count; i++)
    {
        if (net->devices[i].online)
            online++;

        if (!net->devices[i].online)
        {
            printf("[OFFLINE]     %s\n",
                   net->devices[i].name);
        }
        else if (i == reference)
        {
            printf("[REFERENCE]   %s\n",
                   net->devices[i].name);
        }
        else
        {
            result = bfs(net, reference, i);

            if (result.found)
            {
                reachable++;

                printf("[REACHABLE]   %s\n",
                       net->devices[i].name);
            }
            else
            {
                printf("[UNREACHABLE] %s\n",
                       net->devices[i].name);
            }
        }
    }

    printf("\nCABLE DIAGNOSIS\n\n");

    for (i = 0; i < net->count; i++)
    {
        for (j = i + 1; j < net->count; j++)
        {
            if (net->matrix[i][j] < 0)
            {
                broken++;

                printf("[FAILED] %s <--> %s\n",
                       net->devices[i].name,
                       net->devices[j].name);
            }
        }
    }

    if (broken == 0)
        printf("[OK] No failed cables.\n");

    health = reachable * 100.0 / (net->count - 1);

    title("DIAGNOSTIC SUMMARY");

    printf("Total devices      : %d\n", net->count);

    printf("Online devices     : %d\n", online);

    printf("Offline devices    : %d\n",
           net->count - online);

    printf("Failed cables      : %d\n", broken);

    printf("Reachable devices  : %d / %d\n",
           reachable, net->count - 1);

    printf("\nConnectivity health:\n");

    healthBar(health);

    printf("\nOverall status: ");

    if (health == 100.0 && broken == 0)
        printf("HEALTHY\n");

    else if (health >= 75.0)
        printf("WARNING\n");

    else if (health >= 50.0)
        printf("DEGRADED\n");

    else
        printf("CRITICAL\n");

    printf("\nRECOMMENDATIONS\n");

    if (online < net->count)
        printf("- Restore offline devices.\n");

    if (broken > 0)
        printf("- Restore failed cables.\n");

    if (!net->devices[reference].online)
        printf("- Restore the reference device first.\n");

    else if (reachable < net->count - 1)
        printf("- Review disconnected parts of the graph.\n");

    if (health == 100.0 && broken == 0)
        printf("- No connectivity problems detected.\n");

    line();
}


/* ====================================================
                  FAILURE SIMULATION
   ==================================================== */

void changeDeviceStatus(Network *net, int status)
{
    int id;

    if (net->count == 0)
    {
        printf("No devices available.\n");
        return;
    }

    displayDevices(net);

    id = readInt("\nSelect device ID: ",
                 1, net->count) - 1;

    net->devices[id].online = status;

    printf("\n%s is now %s.\n",
           net->devices[id].name,
           status ? "ONLINE" : "OFFLINE");
}


void changeCableStatus(Network *net, int status)
{
    int a;
    int b;
    int weight;

    if (!selectPair(net, &a, &b))
        return;

    weight = net->matrix[a][b];

    if (weight == 0)
    {
        printf("[ERROR] Cable does not exist.\n");
        return;
    }

    if (status == 0)
    {
        setConnection(net, a, b, -abs(weight));

        printf("\nCable failure simulated.\n");
    }
    else
    {
        setConnection(net, a, b, abs(weight));

        printf("\nCable restored successfully.\n");
    }
}


void restoreNetwork(Network *net)
{
    int i;
    int j;

    for (i = 0; i < net->count; i++)
    {
        net->devices[i].online = 1;

        for (j = 0; j < net->count; j++)
        {
            net->matrix[i][j] =
                abs(net->matrix[i][j]);
        }
    }

    printf("\n[SUCCESS] All simulated failures restored.\n");

    printf("Permanently removed connections remain absent.\n");
}


/* ====================================================
                    FILE MANAGEMENT
   ==================================================== */

void saveNetwork(const Network *net)
{
    FILE *file;

    int i;
    int j;
    int failed;

    file = fopen(SAVE_FILE, "w");

    if (file == NULL)
    {
        printf("[ERROR] Cannot create save file.\n");
        return;
    }

    fprintf(file, "%s\n", net->name);

    fprintf(file, "%d\n", net->count);

    for (i = 0; i < net->count; i++)
    {
        fprintf(file, "%s %d %d\n",
                net->devices[i].name,
                net->devices[i].type,
                net->devices[i].online);
    }

    for (i = 0; i < net->count; i++)
    {
        for (j = 0; j < net->count; j++)
        {
            fprintf(file, "%d ", net->matrix[i][j]);
        }

        fprintf(file, "\n");
    }

    failed = ferror(file);

    if (fclose(file) != 0)
        failed = 1;

    if (failed)
        printf("[ERROR] Could not finish saving.\n");

    else
        printf("\n[SUCCESS] Network saved to %s.\n",
               SAVE_FILE);
}


/*
    Read a bounded integer from the save file.
*/

int readFileInt(FILE *file, int *value, int min, int max)
{
    char token[32];
    char *end;
    long number;

    if (fscanf(file, "%31s", token) != 1)
        return 0;

    errno = 0;

    number = strtol(token, &end, 10);

    if (end == token || *end != '\0' ||
        errno == ERANGE ||
        number < min || number > max)
    {
        return 0;
    }

    *value = (int)number;

    return 1;
}


int validFileName(const char *name)
{
    int i;

    if (name[0] == '\0')
        return 0;

    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)name[i]) &&
            name[i] != '_' &&
            name[i] != '-')
        {
            return 0;
        }
    }

    return 1;
}


int readNetworkFile(FILE *file, Network *temp)
{
    int i;
    int j;
    int count;

    initializeNetwork(temp);

    if (fscanf(file, "%29s", temp->name) != 1)
        return 0;

    if (!validFileName(temp->name))
        return 0;

    if (!readFileInt(file, &count, 0, MAX_DEVICES))
        return 0;

    for (i = 0; i < count; i++)
    {
        Device device;

        if (fscanf(file, "%29s", device.name) != 1)
            return 0;

        if (!validFileName(device.name))
            return 0;

        if (nameExists(temp, device.name))
            return 0;

        if (!readFileInt(file, &device.type, 1, 5))
            return 0;

        if (!readFileInt(file, &device.online, 0, 1))
            return 0;

        temp->devices[i] = device;

        temp->count++;
    }

    for (i = 0; i < count; i++)
    {
        for (j = 0; j < count; j++)
        {
            if (!readFileInt(file,
                             &temp->matrix[i][j],
                             -MAX_LATENCY,
                             MAX_LATENCY))
            {
                return 0;
            }
        }
    }

    /* Validate the undirected graph */

    for (i = 0; i < count; i++)
    {
        if (temp->matrix[i][i] != 0)
            return 0;

        for (j = 0; j < count; j++)
        {
            if (temp->matrix[i][j] !=
                temp->matrix[j][i])
            {
                return 0;
            }
        }
    }

    return 1;
}


void loadNetwork(Network *net)
{
    FILE *file;

    Network temp;

    int success;

    file = fopen(SAVE_FILE, "r");

    if (file == NULL)
    {
        printf("[ERROR] Save file not found.\n");
        return;
    }

    success = readNetworkFile(file, &temp);

    fclose(file);

    if (!success)
    {
        printf("[ERROR] Invalid network file.\n");
        return;
    }

    *net = temp;

    printf("\n[SUCCESS] Network loaded successfully.\n");

    printf("Network name: %s\n", net->name);
    printf("Devices: %d\n", net->count);
}


/* ====================================================
                 DEMONSTRATION NETWORK
   ==================================================== */

void loadDemo(Network *net)
{
    initializeNetwork(net);

    strcpy(net->name, "UniversityLab");

    net->count = 7;

    net->devices[0] = (Device){"Router1", 1, 1};

    net->devices[1] = (Device){"SwitchA", 2, 1};

    net->devices[2] = (Device){"SwitchB", 2, 1};

    net->devices[3] = (Device){"SwitchC", 2, 1};

    net->devices[4] = (Device){"Server1", 4, 1};

    net->devices[5] = (Device){"PC1", 3, 1};

    net->devices[6] = (Device){"PC2", 3, 1};

    setConnection(net, 0, 1, 50);

    setConnection(net, 1, 4, 40);

    setConnection(net, 0, 2, 5);

    setConnection(net, 2, 3, 10);

    setConnection(net, 3, 4, 5);

    setConnection(net, 0, 5, 2);

    setConnection(net, 0, 6, 3);

    title("DEMONSTRATION NETWORK LOADED");

    printf("Network: UniversityLab\n\n");

    printf("             PC1          PC2\n");
    printf("              |            |\n");
    printf("             2ms          3ms\n");
    printf("               \\          /\n");
    printf("                  Router1\n");
    printf("                 /       \\\n");
    printf("              50ms       5ms\n");
    printf("               /           \\\n");
    printf("           SwitchA       SwitchB\n");
    printf("              |              |\n");
    printf("             40ms           10ms\n");
    printf("              |              |\n");
    printf("              |          SwitchC\n");
    printf("               \\            /\n");
    printf("                \\        5ms\n");
    printf("                  Server1\n");

    printf("\nRecommended algorithm comparison:\n");
    printf("Source      : Router1 (ID 1)\n");
    printf("Destination : Server1 (ID 5)\n");
}


/* ====================================================
                      SUBMENUS
   ==================================================== */

void deviceMenu(Network *net)
{
    int choice;

    do
    {
        title("DEVICE MANAGEMENT");

        printf("[1] Add device\n");
        printf("[2] Remove device\n");
        printf("[3] Display devices\n");

        printf("\n[0] Return\n\n");

        choice = readInt("Choice: ", 0, 3);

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
        title("CONNECTION MANAGEMENT");

        printf("[1] Add or modify connection\n");
        printf("[2] Remove connection\n");
        printf("[3] Display connections\n");
        printf("[4] Display adjacency matrix\n");

        printf("\n[0] Return\n\n");

        choice = readInt("Choice: ", 0, 4);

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
        title("PATHFINDING CENTER");

        printf("[1] Test connectivity\n");
        printf("[2] Minimum hops (BFS)\n");
        printf("[3] Minimum latency (Dijkstra)\n");
        printf("[4] Compare both algorithms\n");

        printf("\n[0] Return\n\n");

        choice = readInt("Choice: ", 0, 4);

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
                    printf("\n[SUCCESS] Devices are connected.\n");

                else
                    printf("\n[FAILED] Devices are disconnected.\n");

                break;

            case 2:

                title("BREADTH-FIRST SEARCH");

                result = bfs(net, source, destination);

                displayPath(net, result);

                break;

            case 3:

                title("DIJKSTRA ALGORITHM");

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
        title("FAILURE SIMULATION & REPAIR");

        printf("[1] Turn off device\n");
        printf("[2] Restore device\n");

        printf("[3] Simulate cable failure\n");
        printf("[4] Restore cable\n");

        printf("[5] Restore entire network\n");

        printf("\n[0] Return\n\n");

        choice = readInt("Choice: ", 0, 5);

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
        }

        if (choice != 0)
            pauseProgram();

    } while (choice != 0);
}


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

        printf("Current network : %s\n", network.name);

        printf("Devices         : %d / %d\n",
               network.count, MAX_DEVICES);

        line();

        printf("\n NETWORK MANAGEMENT\n\n");

        printf("  [1]  Create new network\n");
        printf("  [2]  Manage devices\n");
        printf("  [3]  Manage connections\n");
        printf("  [4]  Display network\n");

        printf("\n NETWORK ANALYSIS\n\n");

        printf("  [5]  Pathfinding center\n");
        printf("  [6]  Run network diagnosis\n");

        printf("\n SIMULATION\n\n");

        printf("  [7]  Failure simulation and repair\n");
        printf("  [8]  Load demonstration network\n");

        printf("\n FILE MANAGEMENT\n\n");

        printf("  [9]  Save network\n");
        printf("  [10] Load saved network\n");

        printf("\n  [0]  Exit\n\n");

        line();

        choice = readInt("Enter your choice: ", 0, 10);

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

                printf("\nThank you for using NetRescue!\n");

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