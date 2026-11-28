#ifndef MENU_H
#define MENU_H

/* A főmenü pontjai; a számok a specifikáció 3. fejezetében szereplőkkel egyeznek. */
typedef enum {
    MENU_EXIT = 0,
    MENU_OPEN = 1,
    MENU_NEW = 2,
    MENU_ADD = 3,
    MENU_EDIT = 4,
    MENU_DELETE = 5,
    MENU_SEARCH = 6,
    MENU_LIST = 7,
    MENU_SAVE = 8
} MenuItem;

/* Letörli a képernyőt, és kiírja a menüt. A dictionary_name a megnyitott szótár
   neve, vagy NULL, ha nincs megnyitott szótár (ilyenkor csak a megnyitás,
   az új szótár és a kilépés látszik). */
void menu_print(const char *dictionary_name);

/* Csak a fejlécet írja ki (a képernyő törlése után): ez marad felül egy menüpont futása közben. */
void menu_print_header(const char *dictionary_name);

/* Beolvas egy menüválasztást. Visszaadja a számot; -1, ha nem szám; 0 (kilépés), ha vége a bemenetnek. */
int menu_read_choice(void);

/* Igaz (1), ha a menüpont létezik és az adott állapotban használható. */
int menu_item_available(int choice, int dictionary_open);

/* Kiírja, miért nem használható a választott menüpont. */
void menu_print_error(int choice, int dictionary_open);

/* Megvárja az Entert, hogy a felhasználó elolvashassa az eredményt, mielőtt a menü újrarajzolódik. */
void menu_wait_for_enter(void);

#endif
