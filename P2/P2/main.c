/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Martin Tubio Suarez LOGIN 1: m.tubio@udc.es
 * AUTHOR 2: Pedro Gomez Osorio LOGIN 2: pedro.gomez.osorio@udc.es
 * GROUP: 2.1
 * DATE: 11 / 03 / 2024
 */

#include <stdio.h>
#include <string.h>
#include "types.h"
#include "user_list.h"

#define MAX_BUFFER 255


void emptySongList(tListS *songList) {

/*
 *  Objetivo: vacíar una lista de canciones
 *  Entrada: lista a vacíar
 *  Salida: lista vacía
 *  Precondición: la lista no está vacía
 */

    tPosS posS;     // posición auxiliar para vacíar la lista

    posS = lastS(*songList);    // comenzamos por el final

    while (posS != NULLS) {     // iteramos hasta vacíar la lista por completo

        deleteAtPositionS(posS, songList);  // eliminamos el elemento

        posS = lastS(*songList);    // seleccionamos ahora el nuevo último elemento (el anterior al que ya borramos)

    }

}


void opNew(char *param1, char *param2, tListU *L) {

    tItemU itemU;   // variable auxiliar para realizar la inserción en la lista

    if ((findItemU(param1, *L) == NULLU) && param2 != NULL) {   // comprobamos si el usuario ya existe y que param2 sea válido

        if (((strcmp(param2, "basic") == 0) || (strcmp(param2, "pro") == 0)) && (strlen(param1) <= NAME_LENGTH_LIMIT)) {    // filtramos los parámetros

            strcpy(itemU.userName, param1);     // insertamos el nombre en el usuario
            itemU.totalPlayTime = 0;    // inicializamos su tiempo de reproducción a cero

            createEmptyListS(&itemU.songList);  // inicializamos su lista de canciones

            if (strcmp(param2, "basic") == 0) {     // fijamos la categoría correspondiente al parámetro introducido

                itemU.userCategory = basic;

            } else {

                itemU.userCategory = pro;

            }

            if (!insertItemU(itemU, L)) {      // la inserción no se produce correctamente

                printf("+ Error: New not possible\n");

            } else {    // se inserta correctamente

                printf("* New: user %s category %s\n", param1, param2);

            }

        } else {
            printf("+ Error: New not possible\n");      // la categoría o nombre de usuario dados no son válidos
        }

    } else {
        printf("+ Error: New not possible\n");      // el usuario ya existe o los parámetros de entrada no son válidos
    }

}


void opDelete(char *param1, tListU *L) {

    tItemU itemU;   // variable auxiliar para obtener la categoría del usuario que se está borrando
    tPosU posU;     // variable utilizada para buscar la posición del usuario
    char *category;     // variable auxiliar para pasar a string la categoría del usuario

    if (param1 != NULL) {   // el parametro correspondiente al nombre es válido

        posU = findItemU(param1, *L);   // buscamos la posición del usuario

        if (posU != NULLU) {    // el usuario existe en la lista

            itemU = getItemU(posU, *L);     // obtenemos los datos del usuario para ver su categoría

            if (itemU.userCategory == basic) {      // según su categoría la asignamos a la variable auxiliar category

                category = "basic";

            } else {

                category = "pro";

            }

            if (!isEmptyListS(itemU.songList)) {    // su lista de canciones no está vacía

                emptySongList(&itemU.songList);     // la vaciamos para cumplir la preCd de deleteAtPosition()

            }

            deleteAtPositionU(posU, L);     // borramos el usuario en la posición determinada

            printf("* Delete: user %s category %s totalplaytime %d\n", itemU.userName, category, itemU.totalPlayTime);

        } else {
            printf("+ Error: Delete not possible\n");   // el usuario no existe en la lista
        }

    } else {
        printf("+ Error: Delete not possible\n");   // el parámetro de entrada no es válido
    }

}


void opAdd(char *param1, char *param2, tListU *L) {

    tItemU itemU;   // variable auxiliar para tomar los datos del usuario y trabajar con ellos
    tItemS itemS;   // variable para realizar la inserción de una canción en la lista de canciones
    tPosU posU;     // variable auxiliar para realizar la búsqueda del usuario en la lista
    tPosS posS;     // variable auxiliar para buscar si la canción a insertar ya existe

    if (param1 != NULL && param2 != NULL) {     // verificamos que los parámetros de entrada sean válidos

        posU = findItemU(param1, *L);   // buscamos la posición del usuario en la lista

        if (posU != NULLU) {    // el usuario existe en la lista

            itemU = getItemU(posU, *L);     // tomamos los datos del usuario para trabajar con ellos

            posS = findItemS(param2, itemU.songList);   // vemos si la canción que queremos insertar existe en su lista de canciones

            if (posS == NULLS) {    // la canción no existe en la lista

                strcpy(itemS.songTitle, param2);    // insertamos el nombre en la canción
                itemS.playTime = 0;     // inicializamos su tiempo de reproducción a cero

                if (insertItemS(itemS, NULLS, &itemU.songList)) {   // insertamos la canción en la lista de canciones del usuario

                    printf("* Add: user %s adds song %s\n", itemU.userName, itemS.songTitle);   // se inserta con éxito

                    updateItemU(itemU, posU, L);    // actualizamos los datos del usuario en la lista con los cambios realizados

                } else {
                    printf("+ Error: Add not possible\n");      // la inserción no se produce correctamente
                }

            } else {
                printf("+ Error: Add not possible\n");      // la canción ya existe en la lista
            }

        } else {
            printf("+ Error: Add not possible\n");      // el usuario no existe en la lista
        }

    } else {
        printf("+ Error: Add not possible\n");      // los parámetros de entrada no son válidos
    }

}


void opUpgrade(char *param1, tListU *L) {

    tItemU itemU;   // variable auxiliar para tomar los datos del usuario y trabajar con ellos
    tPosU posU;     // variable auxiliar para buscar la posición del usuario en la lista

    if (param1 != NULL) {       // filtramos el parámetro de entrada

        posU = findItemU(param1, *L);       // buscamos el usuario en la lista

        if (posU != NULLU) {    // el usuario existe en la lista

            itemU = getItemU(posU, *L);     // tomamos sus datos para trabajar con ellos

            if (itemU.userCategory == basic) {      // unicamente procedemos si su categoría es basic

                itemU.userCategory = pro;       // actualizamos su categoría a pro
                updateItemU(itemU, posU, L);        // actualizamos el usuario en la lista con los cambios efectuados

                printf("* Upgrade: user %s category %s\n", itemU.userName, "pro");

            } else {
                printf("+ Error: Upgrade not possible\n");      // si su categoría es pro
            }

        } else {
            printf("+ Error: Upgrade not possible\n");      // el usuario no existe en la lista
        }

    } else {
        printf("+ Error: Upgrade not possible\n");      // el parámetro de entrada no es válido
    }
}


void opPlay(char *param1, char *param2, char *param3, tListU *L) {

    tItemU itemU;   // variable auxiliar para tomar los datos del usuario y trabajar con ellos
    tPosU posU;     // variable auxiliar para obtener la posición del usuario en la lista
    tItemS itemS;   // variable auxiliar para tomar los datos de la canción y trabajar con ellos
    tPosS posS;     // variable auxiliar para obtener la posición de la canción en la lista de canciones
    tPlayTime time;     // variable que almacenará el tiempo máximo introducido como parámetro
    char *filter;      // variable auxiliar que nos permitirá filtrar la entrada maxtime mediante strtol()

    if (param1 != NULL && param2 != NULL && param3 != NULL) {       // verificamos que los parámetros de entrada son válidos

        posU = findItemU(param1, *L);       // buscamos la posición del usuario en la lista

        time = strtol(param3, &filter,10);    // empleamos strtol() pues la cantidad de minutos será pequeña y no tendremos
                                                            // overflow de long a int, esta funcion nos permite filtrar mejor la entrada que atoi()

        if (posU != NULLU && strcmp(filter, "\0") == 0) {   // el usuario existe y el valor maxTime es válido

            itemU = getItemU(posU, *L);     // tomamos los datos del usuario para trabajar con ellos

            posS = findItemS(param2, itemU.songList);       // buscamos la canción que queremos reproducir en su lista de canciones

            if (posS != NULLS) {        // la canción existe en la lista

                itemS = getItemS(posS, itemU.songList);     // tomamos los datos de la canción para trabajar con ellos

                itemS.playTime += time;     // incrementamos el tiempo de reproducción de la canción
                itemU.totalPlayTime += time;        // incrementamos el tiempo de reproducción total del usuario

                updateItemS(itemS, posS, &itemU.songList);      // actualizamos los datos de la canción con los cambios realizados
                updateItemU(itemU, posU, L);        // actualizamos los datos del usuario con los cambios realizados

                printf("* Play: user %s plays song %s playtime %d totalplaytime %d\n", itemU.userName, itemS.songTitle, itemS.playTime, itemU.totalPlayTime);

            } else {
                printf("+ Error: Play not possible\n");     // la canción no existe en la lista de canciones
            }

        } else {
            printf("+ Error: Play not possible\n");     // el usuario o el valos maxTime no son válidos
        }

    } else {
        printf("+ Error: Play not possible\n");     // los parámetros de entrada no son válidos
    }

}


void opStats(tListU L) {

    int numBasicUsers, numProUsers;     // variables para llevar la cuenta de los tipos de usuarios
    int numBasicPlays, numProPlays;     // variables para llevar la cuenta del tiempo de reproducción de cada tipo de usuario
    float playsBasicAverage, playsProAverage;       // variables para calcular la media de reproducciones de cada tipo de usuario
    char *category;     // variable auxiliar para pasar a string la categoría de usuario
    tItemU itemU;       // variable auxiliar para tomar los datos del usuario y trabajar con ellos
    tPosU posU;         // variable auxiliar para obtener la posición del usuario en la lista
    tItemS itemS;       // variable auxiliar para tomar los datos de la canción y trabajar con ellos
    tPosS posS;         // variable auxiliar para obtener la posición de la cancion en la lista de canciones

    if (!isEmptyListU(L)) {     // la lista de usuarios no está vacía

        numBasicUsers = 0;      // inicializamos los contadores a cero
        numProUsers = 0;
        numBasicPlays = 0;
        numProPlays = 0;

        posU = firstU(L);       // obtenemos la primera posición de la lista

        while (posU != NULLU) {     // iteramos hasta el final de la lista

            itemU = getItemU(posU, L);      // tomamos los datos del usuario en la posición dada

            if (itemU.userCategory == basic) {      // su categoría es basic

                category = "basic";     // asignamos su categoría a la variable auxiliar category
                numBasicUsers++;        // incrementamos el contador de su tipo de usuario
                numBasicPlays += itemU.totalPlayTime;       // incrementamos el contador del tiempo de reproducción de su tipo de usuario

            } else {

                category = "pro";       // asignamos su categoría a la variable auxiliar category
                numProUsers++;          // incrementamos el contador de su tipo de usuario
                numProPlays += itemU.totalPlayTime;     // incrementamos el contador del tiempo de reproducción de su tipo de usuario

            }

            printf("User %s category %s totalplaytime %d\n", itemU.userName, category, itemU.totalPlayTime);        // imprimimos los datos del usuario

            if (!isEmptyListS(itemU.songList)) {    // su lista de canciones no está vacía

                posS = firstS(itemU.songList);      // obtenemos la primera posición de la lista de canciones

                while (posS != NULLS) {     // iteramos hasta el final de la lista

                    itemS = getItemS(posS, itemU.songList);     // obtenemos los datos de la canción para realizar la impresión

                    printf("Song %s playtime %d\n", itemS.songTitle, itemS.playTime);       // imprimimos los datos de la canción

                    posS = nextS(posS, itemU.songList);     // obtenemos la posición siguiente en la lista de canciones
                }

                printf("\n");

            } else {        // su lista de canciones está vacía

                printf("No songs\n");
                printf("\n");

            }

            posU = nextU(posU, L);      // obtenemos la posición siguiente en la lista de usuarios
        }

        if (numBasicUsers == 0) {       // el número de usuarios categoría basic es 0

            playsBasicAverage = 0;      // su tiempo medio de reproducción es 0

        } else {    // el número de usuarios categoría basic no es 0

            playsBasicAverage = ((float) numBasicPlays / (float) numBasicUsers);    // calculamos el tiempo medio de reproducción

        }

        if (numProUsers == 0) {     // el número de usuarios categoría pro es 0

            playsProAverage = 0;    // su tiempo medio de reproducción es 0

        } else {    // el número de usuarios categoría pro no es 0

            playsProAverage = ((float) numProPlays / (float) numProUsers);      // calculamos el tiempo medio de reproducción

        }

        printf("Category  Users  TimePlay  Average\n");         // imprimimos la tabla con las estadísticas globales de nuestra lista
        printf("Basic     %5d %9d %8.2f\n", numBasicUsers, numBasicPlays, playsBasicAverage);
        printf("Pro       %5d %9d %8.2f\n", numProUsers, numProPlays, playsProAverage);

    } else {
        printf("+ Error: Stats not possible\n");        // la lista de usuarios está vacía
    }

}


void opRemove(char *param1, tListU *L) {

    tItemU itemU;       // variable auxiliar para tomar los datos del usuario y trabajar con ellos
    tPosU posU;         // variable auxiliar para obtener la posición del usuario en la lista
    tPlayTime maxTime;      // variable que almacenará el tiempo máximo introducido como parámetro
    int numValidUsers = 0;      // variable para llevar la cuenta de los usuarios que cumplen las condiciones pedidas
    char *filter;       // variable auxiliar que nos permitirá filtrar la entrada maxtime mediante strtol()

    if (param1 != NULL) {       // verificamos que el parámetro de entrada sea válido

        maxTime = strtol(param1, &filter,10);    // empleamos strtol() pues la cantidad de minutos será suficientemente pequeña y no tendremos
                                                               // overflow de long a int, esta nos permite filtrar mejor la entrada que atoi()

        if (!isEmptyListU(*L) && strcmp(filter, "\0") == 0) {      // la lista no está vacía y el valor de maxTime es válido

            posU = firstU(*L);      // tomamos la primera posición de la lista

            while (posU != NULLU) {     // iteramos hasta el final de la lista

                itemU = getItemU(posU, *L);     // tomamos los datos del usuario para trabajar con ellos

                if (itemU.userCategory == basic && itemU.totalPlayTime >= maxTime) {        // el usuario cumple las condiciones buscadas

                    numValidUsers++;    // incrementamos el contador de los usuarios que cumplen las condiciones

                    emptySongList(&itemU.songList);     // vaciamos la lista de canciones, sabemos que no está vacía ya que el usuario tiene tiempo de reproducción

                    deleteAtPositionU(posU, L);     // borramos el usuario en su posición en la lista

                    printf("Removing user %s totalplaytime %d\n", itemU.userName, itemU.totalPlayTime);

                }

                posU = nextU(posU, *L);     // obtenemos la siguiente posición para continuar iterando

            }

            if (numValidUsers == 0) {       // el número de usuarios que cumplen las condiciones es cero

                printf("+ Error: Remove not possible\n");

            }

        } else {        // la lista está vacía o el valor de maxTime no es válido
            printf("+ Error: Remove not possible\n");
        }

    } else {
        printf("+ Error: Remove not possible\n");       // el parámetro de entrada no es válido
    }

}


void processCommand(char *commandNumber, char command, char *param1, char *param2, char *param3, tListU *L) {

    switch (command) {      // switch con todas las operaciones válidas

        case 'N':   // operación New

            printf("********************\n");
            printf("%s %c: user %s category %s\n", commandNumber, command, param1, param2);

            opNew(param1, param2, L);       // pasamos param1 (nombre), param2 (categoría) y lista a modificar

            break;

        case 'D':   // operación Delete

            printf("********************\n");
            printf("%s %c: user %s\n", commandNumber, command, param1);

            opDelete(param1, L);        // pasamos param1 (nombre) y lista a modificar

            break;

        case 'A':   // operación Add

            printf("********************\n");
            printf("%s %c: user %s song %s\n", commandNumber, command, param1, param2);

            opAdd(param1, param2, L);   // pasamos param1 (nombre), param2 (cancion) y lista a modificar

            break;

        case 'U':   // operación Upgrade

            printf("********************\n");
            printf("%s %c: user %s\n", commandNumber, command, param1);

            opUpgrade(param1, L);       // pasamos param1 (nombre) y lista a modificar

            break;

        case 'P':   // operación Play

            printf("********************\n");
            printf("%s %c: user %s song %s minutes %s\n", commandNumber, command, param1, param2, param3);

            opPlay(param1, param2, param3, L);      // pasamos param1 (nombre), param2 (cancion), param3 (minutos de reproducción) y lista a modificar

            break;

        case 'S':   // operación Stats

            printf("********************\n");
            printf("%s %c:\n", commandNumber, command);

            opStats(*L);    // pasamos la lista por valor únicamente para leerla

            break;

        case 'R':   // operación Remove

            printf("********************\n");
            printf("%s %c: maxtime %s\n", commandNumber, command, param1);

            opRemove(param1, L);    // pasamos param1 (maxTime) y lista a modificar

            break;

        default:    // operación no existente

            printf("********************\n");
            printf("Operacion NO valida\n");

            break;

    }

}


void readTasks(char *filename) {

    tListU listU;   // creamos la lista de usuarios

    createEmptyListU(&listU);       // inicializamos la lista de usuarios

    FILE *f = NULL;
    int tasksCounter = 0;    // variable que llevará la cuenta de las operaciones procesadas en el fichero
    char *commandNumber, *command, *param1, *param2, *param3;
    const char delimiters[] = " \n\r";
    char buffer[MAX_BUFFER];

    f = fopen(filename, "r");

    if (f != NULL) {

        while (fgets(buffer, MAX_BUFFER, f)) {
            commandNumber = strtok(buffer, delimiters);
            command = strtok(NULL, delimiters);
            param1 = strtok(NULL, delimiters);
            param2 = strtok(NULL, delimiters);
            param3 = strtok(NULL, delimiters);

            if (command == NULL || strlen(command) > 1) {      // comando no válido pasamos el caracter vacío para que el switch lo detecte correctamente

                processCommand(commandNumber, '\0', param1, param2, param3, &listU);

            } else {    // si el comando es válido pasamos el caracter correspondiente

                processCommand(commandNumber, command[0], param1, param2, param3, &listU);

            }

            tasksCounter++;     // incrementamos el contador de operaciones procesadas
        }

        if (tasksCounter == 0) {     // una vez termina de leer el fichero el número de operaciones procesadas es 0

            printf("********************\n");
            printf("File %s is empty.\n", filename);        // entonces el fichero está vacío

        }

        fclose(f);

    } else {
        printf("Cannot open file %s.\n", filename);
    }
}


int main(int nargs, char **args) {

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