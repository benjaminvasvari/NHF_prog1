#ifndef FILE_H
#define FILE_H

#include "szotar.h"

#define DICTIONARY_EXT ".txt"
#define DICTIONARY_DIR "szotarak"

/* A szótárat a dict->file_name nevű fájlba írja (a fájl korábbi tartalmát felülírja).
   Visszatérés: 1 siker, 0 hiba. */
int dictionary_save(const Dictionary *dict);

/* Betölti a szótárat a fájlból. Sikernél 1-et ad és *dict-be teszi a szótárat (mentettnek jelölve);
   hibánál hibaüzenetet ír, 0-t ad, és *dict-et nem módosítja. A hibás szócikksorokat a
   sorszámukkal jelzi és kihagyja. */
int dictionary_load(const char *file_name, Dictionary *dict);

/* A mappában található szótárfájlok nevei (kiterjesztés nélkül), ábécésorrendben.
   A darabszámot a count-ba írja. Nincs találat vagy hiba esetén NULL és 0. A hívó szabadítja fel. */
char **dictionary_list_files(const char *directory, int *count);

/* A fájl elérési útjából csak a fájlnevet adja vissza (a mappa nélkül); nem másol, nem kell felszabadítani. */
const char *dictionary_display_name(const char *path);

#endif
