/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Martin Tubio Suarez LOGIN 1: m.tubio@udc.es
 * AUTHOR 2: Pedro Gomez Osorio LOGIN 2: pedro.gomez.osorio@udc.es
 * GROUP: 2.1
 * DATE: 11 / 03 / 2024
 */

#ifndef USER_LIST_H
#define USER_LIST_H

#include <stdlib.h>
#include "types.h"
#include "song_list.h"
#define NULLU NULL

typedef struct tNode *tPosU;

typedef struct tItemU {
    tUserName userName;
    tPlayTime totalPlayTime;
    tUserCategory userCategory;
    tListS songList;
} tItemU;

typedef struct tNode {
    tItemU data;
    tPosU next;
} tNode;

typedef tPosU tListU;


// en todas las funciones, excepto createEmptyList, que la lista esté inicializada es una precondición

void createEmptyListU(tListU *L);
/*
 *  Objetivo: crear una lista vacía e inicializarla
 *  Salida: una lista vacía
*/

bool insertItemU(tItemU d, tListU *L);
/*
 *  Objetivo: - Posición NULL -> añade el elemento al final de la lista
 *            - Otra posición -> el elemento queda insertado antes del que ocupa la posición indicada
 *  Entradas: - Item: elemento a insertar
 *            - Position: posición donde realizar la inserción
 *            - List: lista donde insertaremos el elemento
 *  Salida: lista con la inserción, true si se pudo realizar, false en caso contrario
 *  Precondición: Position es una posición válida o NULL
 *  Postcondición: Las posiciones de los elementos existentes antes de la inserción pudieron haber variado
 */

void updateItemU(tItemU d, tPosU p, tListU *L);
/*
 *  Objetivo: modificar el contenido de un elemento de la lista
 *  Entradas: - Item -> nuevo contenido a asignar al elemento en Position
 *            - Position -> posición del elemento que queremos modificar
 *            - List -> lista a modificar
 *  Salida: lista con el elemento modificado
 *  Precondición: Position es una posición válida de la lista
 */

void deleteAtPositionU(tPosU p, tListU *L);
/*
 *  Objetivo: eliminar de la lista un elemento en una posición
 *  Entradas: - Position -> posición del elemento a eliminar
 *            - List -> lista a modificar
 *  Salida: List sin el elemento a eliminar
 *  Precondición: Position es una posición válida y la lista de canciones del usuario está vacía
 *  Postcondición: las posiciones de los elementos de la lista pudieron haber variado
 */

tPosU findItemU(tUserName n, tListU L);
/*
 *  Objetivo: buscar la posición de cierto elemento
 *  Entradas: - Item -> elemento a buscar
 *            - List -> lista donde realizar la búsqueda
 *  Salida: posición del elemento encontrado o LNULL si no se encuentra
 */

bool isEmptyListU(tListU L);
/*
 *  Objetivo: determinar si la lista está vacía
 *  Entrada: lista a comprobar
 *  Salida: true si la lista está vacía, false si no lo está
 */

tItemU getItemU(tPosU p, tListU L);
/*
 *  Objetivo: recuperar el contenido de un elemento de la lista
 *  Entradas: - Position -> posición del elemento buscado
 *            - List -> lista donde realizar la búsqueda
 *  Salida: contenido del elemento en Position
 *  Precondición: Position es una posición válida de la lista
 */

tPosU firstU(tListU L);
/*
 *  Objetivo: devolver la posición del primer elemento de la lista
 *  Entrada: lista donde buscarlo
 *  Salida: posición del primer elemento
 *  Precondición: la lista no está vacía
 */

tPosU lastU(tListU L);
/*
 *  Objetivo: devolver la posición del último elemento de la lista
 *  Entrada: lista donde buscarlo
 *  Salida: posición del último elemento
 *  Precondición: la lista no está vacía
 */

tPosU nextU(tPosU p, tListU L);
/*
 *  Objetivo: devolver la posición del elemento anterior al dado
 *  Entradas: - Position -> posición del elemento dado
 *            - List -> lista donde buscarlo
 *  Salida: posición del elemento anterior o LNULL si el dado es el primero
 *  Precondición: Position es una posición válida de la lista
 */

tPosU previousU(tPosU p, tListU L);
/*
 *  Objetivo: devolver la posición del elemento siguiente al dado
 *  Entradas: - Position -> posición del elemento dado
 *            - List -> lista donde buscarlo
 *  Salida: posición del elemento siguiente o LNULL si el dado es el último
 *  Precondición: Position es una posición válida de la lista
 */

#endif
