/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Martin Tubio Suarez LOGIN 1: m.tubio@udc.es
 * AUTHOR 2: Pedro Gomez Osorio LOGIN 2: pedro.gomez.osorio@udc.es
 * GROUP: 2.1
 * DATE: 11 / 03 / 2024
 */

#include "song_list.h"
#include <stdbool.h>
#include <string.h>


void createEmptyListS(tListS *L) {

    L->lastPos = NULLS;     // inicializamos la lista

}

bool insertItemS(tItemS d, tPosS p, tListS *L) {

    tPosS i;    // posición auxiliar que desplazará los elementos para hacer hueco al nuevo

    if (L->lastPos == MAX-1){   // la lista está llena

        return false;

    } else {

        L->lastPos++;

        if (p == NULLS) {   // insertar en la última posición

            L->data[L->lastPos] = d;

        } else {    // insertar en una posición intermedia

            for (i = L->lastPos; i > p; i--) {      // iteramos desplazando todos los elementos una posición
                L->data[i] = L->data[i-1];          // para hacer hueco al elemento a insertar
            }

            L->data[p] = d;     // insertamos el nuevo elemento en la posición deseada

        }
        return true;
    }
}

void updateItemS(tItemS d, tPosS p, tListS *L) {

    L->data[p] = d;     // cambiamos el contenido del elemento situado en la posición indicada

}

void deleteAtPositionS(tPosS p, tListS *L) {

    tPosS i;    // posición auxiliar que recorrerá la lista moviendo los elementos

    L->lastPos--;       // decrementamos la posición final ya que tendremos un elemento menos

    for (i = p; i <= L->lastPos; i++) {     // iteramos desplazando los elementos hacia el principio de la lista
        L->data[i] = L->data[i+1];          // para sustituír el hueco generado por el elemento que queremos eliminar
    }

}

tPosS findItemS(tSongTitle n, tListS L) {

    tPosS p;    // posición auxiliar que recorrerá la lista en busca del elemento

    if (L.lastPos == NULLS) {   // la lista está vacía

        return NULLS;

    } else {

        for (p = 0; (p < L.lastPos) && (strcmp(L.data[p].songTitle, n) != 0); p++);     // iteramos buscando la posición donde se encuentra el elemento

        if (strcmp(L.data[p].songTitle, n) == 0) {      // encontramos el elemento

            return p;   // devolvemos la posición donde está

        } else {

            return NULLS;   // devolvemos la posición nula al no encontrarlo

        }

    }
}

bool isEmptyListS(tListS L) {

    return L.lastPos == NULLS;  // si la ultima posición es la nula la lista está vacía

}

tItemS getItemS(tPosS p, tListS L) {

    return L.data[p];   // devolvemos los datos almacenados en la posición indicada

}

tPosS firstS(__attribute__((unused)) tListS L) {

    return 0;   // devolvemos la primera posición de la lista

}

tPosS lastS(tListS L) {

    return L.lastPos;   // devolvemos la última posición de la lista

}

tPosS previousS(tPosS p, __attribute__((unused)) tListS L) {

    return --p;     // devolvemos la posición anterior a la dada

}

tPosS nextS(tPosS p, tListS L) {

    if (p == L.lastPos) {   // no hay posición siguiente a la última

        return NULLS;

    } else {

        return ++p;     // devolvemos la posición siguiente a la dada si no es la última

    }

}