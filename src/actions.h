#ifndef ACTIONS_H
#define ACTIONS_H

#include "szotar.h"

/* A menüpontok lebonyolítói. A dict a megnyitott szótár, az is_open jelzi, hogy van-e ilyen. */

/* Szótár megnyitása fájlból (a mentetlen változásokra rákérdez). */
void action_open(Dictionary *dict, int *is_open);

/* Új szótár létrehozása: fájlnév és nyelvnevek bekérése, a fájl létrehozása. */
void action_new(Dictionary *dict, int *is_open);

/* Szócikk felvétele: nyelvenként bekéri a kifejezést. */
void action_add(Dictionary *dict);

/* Az összes szócikk listázása. */
void action_list(const Dictionary *dict);

/* Keresés */
void action_search(const Dictionary *dict);

/* A szótár mentése a fájlba. */
void action_save(Dictionary *dict);

/* szócikk törlése */
void action_delete(Dictionary *dict);

/* szócik módosítása */
void action_edit(Dictionary *dict);

/* Kilépés előtti ellenőrzés. Igazat (1) ad, ha a program kiléphet, 0-t, ha a felhasználó
   a "mégse" lehetőséget választotta. */
int action_exit(Dictionary *dict, int is_open);

#endif
