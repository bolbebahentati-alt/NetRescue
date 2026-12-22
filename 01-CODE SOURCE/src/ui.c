#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include "types.h"
#include "ui.h"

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
    printf("        Simulation et diagnostic de reseaux            \n");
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
            printf("[ERREUR] Saisie trop longue.\n");
            continue;
        }

        errno = 0;

        value = strtol(buffer, &end, 10);

        if (end == buffer)
        {
            printf("[ERREUR] Veuillez saisir un nombre.\n");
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

        printf("[ERREUR] Saisissez un nombre entre %d et %d.\n",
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
            printf("[ERREUR] Maximum %d caracteres.\n",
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

        printf("[ERREUR] Utilisez uniquement des lettres, chiffres, _ ou -.\n");
    }
}


void pauseProgram(void)
{
    char buffer[10];

    printf("\nAppuyez sur ENTREE pour continuer...");

    readLine(buffer, sizeof(buffer));
}
