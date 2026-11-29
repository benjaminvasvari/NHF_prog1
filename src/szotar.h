#ifndef SZOTAR_H
#define SZOTAR_H

/* Egy szócikk: egy sor a táblázatban, nyelvenként egy fordítással. */
typedef struct Entry
{
   char **translations; /* language_count darab szöveg; NULL = hiányzó fordítás */
   struct Entry *next;  /* a lista következő eleme, vagy NULL */
} Entry;

/* A szótár: a fájl neve, a nyelvek nevei (a táblázat fejléce) és a szócikkek listája. */
typedef struct
{
   char *file_name;       /* a szótárfájl neve */
   char **language_names; /* language_count darab nyelvnév */
   int language_count;    /* nyelvek száma (>= 2); ennyi fordítás van minden szócikkben */
   Entry *first;          /* a lista első eleme, üres szótárnál NULL */
   Entry *last;           /* a lista utolsó eleme, üres szótárnál NULL (törlésnél karban kell tartani) */
   int modified;          /* 1, ha vannak mentetlen változtatások */
} Dictionary;

/* Üres szótárat hoz létre; a fájlnevet és a nyelvneveket lemásolja. */
Dictionary dictionary_create(const char *file_name, char **language_names, int language_count);

/* Új, üres szócikket (minden fordítás hiányzik) fűz a lista végére, és visszaadja.
   A szótárat mentetlennek jelöli. */
Entry *entry_add(Dictionary *dict);

/* Megkeresi az első szócikket, amelynek a language_index-edik nyelvű fordítása pontosan
   megegyezik a text szöveggel. Visszatérés: a szócikk címe, vagy NULL, ha nincs ilyen.
   A szótárat nem módosítja. */
Entry *entry_find(const Dictionary *dict, int language_index, const char *text);

/* Kifűzi a target szócikket a listából, és felszabadítja. A target az entry_find által
   visszaadott, a szótárban lévő szócikk legyen. Karbantartja a first és a last pointert,
   és a szótárat mentetlennek jelöli. */
void entry_remove(Dictionary *dict, Entry *target);

/* Beállítja a szócikk language_index-edik nyelvű fordítását; a szöveget lemásolja.
   NULL szöveg a fordítást hiányzóra állítja. A hívó felelőssége a dict->modified beállítása,
   ha meglévő szócikket módosít. */
void translation_set(Entry *entry, int language_index, const char *text);

/* Visszaadja a szócikkek számát. */
int dictionary_entry_count(const Dictionary *dict);

/* Kiírja az összes szócikket sorszámmal, soronként egyet, "|" jellel elválasztva;
   a hiányzó fordítást "-" jelöli. Üres szótárnál ezt közli. */
void dictionary_print(const Dictionary *dict);

/* Kiír egy szócikket, nyelvenként egy sorban ("magyar: alma"). */
void entry_print(const Dictionary *dict, const Entry *entry);

/* Felszabadít mindent, amit a szótár lefoglalt, és üres szótárat hagy maga után. */
void dictionary_free(Dictionary *dict);

/* Igaz (1), ha a két szöveg azonos; az ASCII betűknél a kis- és nagybetű nem számít. */
int text_equals_ignore_case(const char *a, const char *b);

/* Igaz (1), ha a szócikk valamelyik nyelvi mezője (kis-nagybetűtől függetlenül) egyezik a szöveggel. */
int entry_matches_any(const Dictionary *dict, const Entry *entry, const char *text);

#endif
