/*
 * TITLE: PROGRAMMING II LABS
 * SUBTITLE: Practical 2
 * AUTHOR 1: Martin Tubio Suarez LOGIN 1: m.tubio@udc.es
 * AUTHOR 2: Pedro Gomez Osorio LOGIN 2: pedro.gomez.osorio@udc.es
 * GROUP: 2.1
 * DATE: 11 / 03 / 2024
 */

#ifndef PRO2_2023_P2_TYPES_H
#define PRO2_2023_P2_TYPES_H

#define NAME_LENGTH_LIMIT 25
#include <stdbool.h>

typedef char tUserName[NAME_LENGTH_LIMIT];
typedef enum {basic, pro} tUserCategory;
typedef int tPlayTime;
typedef char tSongTitle[NAME_LENGTH_LIMIT];

typedef struct Song{
    tSongTitle songTitle;
    tPlayTime playTime;
} tSong;

#endif //PRO2_2023_P2_TYPES_H
