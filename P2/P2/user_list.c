/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Martin Tubio Suarez LOGIN 1: m.tubio@udc.es
 * AUTHOR 2: Pedro Gomez Osorio LOGIN 2: pedro.gomez.osorio@udc.es
 * GROUP: 2.1
 * DATE: 11 / 03 / 2024
 */

#include "user_list.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


tPosU findPosition(tListU L, tItemU d) {

    tPosU p;    // posicion auxiliar que recorrerá la lista en busca de la posición deseada
    p = L;      // comienza en la primera posición

    while (p->next != NULLU && (strcmp(p->next->data.userName, d.userName) < 0)) {      // iteramos en búsqueda del elemento precedente alfabéticamente al que queremos insertar

        p = p->next;

    }

    return p;   // devolvemos la posición encontrada
}

void createEmptyListU(tListU *L) {

    *L = NULLU;     // inicializamos la lista

}

bool createNode(tPosU *p) {

    *p = malloc(sizeof(struct tNode));  // reserva de memoria para el nuevo nodo de la lista

    return *p != NULLU;     // devolvemos true si se reserva con exito

}

bool insertItemU(tItemU d, tListU *L) {

    tPosU p, q;     // q contendrá los datos del nuevo item, p actuará como posición auxiliar

    if (!createNode(&q)) {

        return false;       // la reserva de memoria no se completa

    } else {

        q->data = d;        // asignamos el contenido del item a insertar
        q->next = NULLU;    // dejamos el campo next en nulo a la espera de ver donde se realizará la inserción

        if (*L == NULLU) {      // insertar en lista vacía

            *L = q;     // lo enlazamos directamente al inicio y mantenemos next como nulo ya que es el único elemento

        } else if (strcmp(d.userName, (*L)->data.userName) < 0) {    // insertar antes del primer item

            q->next = *L;   // introducimos el nuevo elemento antes del primero
            *L = q;

        } else {        // insertar en cualquier otra posicion

            p = findPosition(*L, d);    // buscamos la posición anterior a donde debemos insertar
            q->next = p->next;
            p->next = q;        // introducimos el nuevo elemento despues de la posición encontrada

        }
        return true;
    }

}

void updateItemU(tItemU d, tPosU p, __attribute__((unused)) tListU *L) {

    p->data = d;    // actualizamos los datos del elemento situado en la posición p

}

void deleteAtPositionU(tPosU p, tListU *L) {

    tPosU q;    // posición auxiliar para borrar la posición p

    if (p == *L) {      // borrar en la primera posición

        *L = p->next;

    } else if (p->next == NULLU) {      // borrar en la última posición

        for (q = *L; q->next != p; q = q->next);    // iteramos en busca de la penúltima posición
        q->next = NULLU;    // desenlazamos la última haciendo que la penúltima pase a ser la última

    } else {    // borrar en una posición intermedia

        q = p->next;
        p->data = q->data;
        p->next = q->next;
        p = q;

    }

    free(p);
}

tPosU findItemU(tUserName n, tListU L) {

    tPosU p;    // posición auxiliar que recorrerá la lista buscando el item deseado

    for (p = L; (p != NULLU) && (strcmp(p->data.userName, n) != 0); p = p->next);   // iteramos hasta encontrar el item

    if ((p != NULLU) && (strcmp(p->data.userName, n) == 0)) {

        return p;   // devolvemos la posición si la busqueda tuvo éxito

    } else {

        return NULLU;   // devolvemos la posición nula si no se encontró

    }
}

bool isEmptyListU(tListU L) {

    return L == NULLU;      // devolvemos true si la lista está vacía, false si no

}

tItemU getItemU(tPosU p, __attribute__((unused)) tListU L) {

    return p->data;     // devolvemos los datos en la posición dada

}

tPosU firstU(tListU L) {

    return L;   // devolvemos la posición inicial

}

tPosU lastU(tListU L) {

    tPosU p;    // posición auxiliar que recorrerá la lista en busca del último elemento

    for (p = L; p->next != NULLU; p = p->next);     // iteramos buscando el último elemento

    return p;   // devolvemos la posición del último elemento

}

tPosU nextU(tPosU p, __attribute__((unused)) tListU L) {

    return p->next;     // devolvemos la posición siguiente a la dada

}

tPosU previousU(tPosU p, tListU L) {

    tPosU q;    // posición auxiliar que recorrerá la lista en busca de la posición anterior a la dada

    if (p == L) {   // si damos la posición inicial, no tiene anterior

        return NULLU;

    } else {    // posición distinta a la inicial

        for (q = L; q->next != p; q = q->next);     // iteramos en busca de la posición anterior a la dada

        return q;   // devolvemos la posición buscada

    }
}


