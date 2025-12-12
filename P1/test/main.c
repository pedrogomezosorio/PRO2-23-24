/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 1
 * AUTHOR 1: Martin Tubio Suarez LOGIN 1: m.tubio@udc.es
 * AUTHOR 2: Pedro Gomez Osorio LOGIN 2: pedro.gomez.osorio@udc.es
 * GROUP: 2.1
 * DATE: 22 / 02 / 2024
*/

#include <stdio.h>
#include <string.h>
#include "types.h"

#define MAX_BUFFER 255
#define NAME_LENGTH_LIMIT 25

#ifdef DYNAMIC_LIST
#include "dynamic_list.h"
#endif
#ifdef STATIC_LIST
#include "static_list.h"
#endif

void processCommand(char *commandNumber, char command, char *param1, char *param2, tList *L) {

    int numBasicUsers, numProUsers, numBasicPlays, numProPlays;
    float playsBasicAverage, playsProAverage;
    tItemL item;
    tPosL pos;
    char *category;

    switch (command) {

        case 'N':

            printf("********************\n");
            printf("%s %c: user %s category %s\n", commandNumber, command, param1, param2);

            if ((findItem(param1, *L) == LNULL) && param2 != NULL) {

                if (((strcmp(param2, "basic") == 0) || (strcmp(param2, "pro") == 0)) && (strlen(param1) <= NAME_LENGTH_LIMIT)) {

                    strcpy(item.userName, param1);
                    item.numPlay = 0;

                    if (strcmp(param2, "basic") == 0) {
                        item.userCategory = basic;
                    } else {
                        item.userCategory = pro;
                    }

                    if (!insertItem(item, LNULL, L)) {      // la inserción no se produce correctamente
                        printf("+ Error: New not possible\n");
                    } else {
                        printf("* New: user %s category %s\n", param1, param2);
                    }

                } else {
                    printf("+ Error: New not possible\n");
                }

            } else {
                printf("+ Error: New not possible\n");
            }

            break;

        case 'D':

            printf("********************\n");
            printf("%s %c: user %s\n", commandNumber, command, param1);

            if (!isEmptyList(*L)) {

                pos = findItem(param1, *L);

                if (pos != LNULL) {
                    item = getItem(pos, *L);

                    if (item.userCategory == basic) {
                        category = "basic";
                    } else {
                        category = "pro";
                    }

                    printf("* Delete: user %s category %s numplays %d\n", param1, category, item.numPlay);
                    deleteAtPosition(pos, L);

                } else {
                    printf("+ Error: Delete not possible\n");
                }

            } else {
                printf("+ Error: Upgrade not possible\n");
            }

            break;

        case 'U':

            printf("********************\n");
            printf("%s %c: user %s\n", commandNumber, command, param1);

            if (!isEmptyList(*L)) {

                pos = findItem(param1, *L);

                if (pos != LNULL) {

                    item = getItem(pos, *L);

                    if (item.userCategory == basic) {

                        item.userCategory = pro;
                        updateItem(item, pos, L);
                        printf("* Upgrade: user %s category %s\n", param1, "pro");

                    } else {
                        printf("+ Error: Upgrade not possible\n");
                    }

                } else {
                    printf("+ Error: Upgrade not possible\n");
                }

            } else {
                printf("+ Error: Upgrade not possible\n");
            }

            break;

        case 'P':

            printf("********************\n");
            printf("%s %c: user %s song %s\n", commandNumber, command, param1, param2);

            if (!isEmptyList(*L) && param1 != NULL) {

                pos = findItem(param1, *L);

                if (pos != LNULL && param2 != NULL) {

                    tSong song;
                    strcpy(song.songTitle, param2);

                    item = getItem(pos, *L);
                    item.numPlay++;
                    updateItem(item, pos, L);

                    printf("* Play: user %s plays song %s numplays %d\n", item.userName, song.songTitle, item.numPlay);

                } else {
                    printf("+ Error: Play not possible\n");
                }

            } else {
                printf("+ Error: Play not possible\n");
            }

            break;

        case 'S':

            printf("********************\n");
            printf("%s %c:\n", commandNumber, command);

            if (!isEmptyList(*L)) {

                numBasicUsers = 0;
                numProUsers = 0;
                numBasicPlays = 0;
                numProPlays = 0;

                pos = first(*L);

                while (pos != LNULL) {

                    item = getItem(pos, *L);

                    if (item.userCategory == basic) {

                        category = "basic";
                        numBasicUsers++;
                        numBasicPlays += item.numPlay;

                    } else {

                        category = "pro";
                        numProUsers++;
                        numProPlays += item.numPlay;
                    }

                    printf("User %s category %s numplays %d\n", item.userName, category, item.numPlay);

                    pos = next(pos, *L);
                }

                if (numBasicUsers == 0) {
                    playsBasicAverage = 0;
                } else {
                    playsBasicAverage = ((float) numBasicPlays / (float) numBasicUsers);
                }

                if (numProUsers == 0) {
                    playsProAverage = 0;
                } else {
                    playsProAverage = ((float) numProPlays / (float) numProUsers);
                }

                printf("Category  Users  Plays  Average\n");
                printf("Basic     %5d %6d %8.2f\n", numBasicUsers, numBasicPlays, playsBasicAverage);
                printf("Pro       %5d %6d %8.2f\n", numProUsers, numProPlays, playsProAverage);

            } else {
                printf("+ Error: Stats not possible\n");
            }

            break;

        default:

            printf("********************\n");
            printf("Operacion NO valida.\n");

            break;
    }
}

void readTasks(char *filename) {

    tList list;

    createEmptyList(&list);

    FILE *f = NULL;
    int counter = 0;
    char *commandNumber, *command, *param1, *param2;
    const char delimiters[] = " \n\r";
    char buffer[MAX_BUFFER];

    f = fopen(filename, "r");

    if (f != NULL) {

        while (fgets(buffer, MAX_BUFFER, f)) {
            commandNumber = strtok(buffer, delimiters);
            command = strtok(NULL, delimiters);
            param1 = strtok(NULL, delimiters);
            param2 = strtok(NULL, delimiters);

            if (command == NULL) {
                processCommand(commandNumber, '\0', param1, param2, &list);
            } else {
                processCommand(commandNumber, command[0], param1, param2, &list);
            }

            counter++;
        }

        if (counter == 0) {
            printf("********************\n");
            printf("File %s is empty.\n", filename);
        }

        fclose(f);

    } else {
        printf("Cannot open file %s.\n", filename);
    }
}

int main(int nargs, char **args){

    char *file_name = "new.txt";

    if (nargs > 1) {
        file_name = args[1];
    } else {
        #ifdef INPUT_FILE
            file_name = INPUT_FILE;
        #endif
    }

    readTasks(file_name);

    return 0;
}