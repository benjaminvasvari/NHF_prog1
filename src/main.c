#include <stdio.h>

#include "menu.h"
#include "debugmalloc.h"

int main(void) {
    const char *dictionary_name = NULL;     /* NULL = nincs megnyitott szótár */
    int running = 1;

    while (running) { // dokumentáció milyen függvények milyen paramétereket várnak stb pdf-be
        menu_print(dictionary_name);
        int choice = menu_read_choice();

        if (!menu_item_available(choice, dictionary_name != NULL)) {
            menu_print_error(choice, dictionary_name != NULL);
            menu_wait_for_enter();
            continue;
        }

        switch (choice) {
            case MENU_OPEN:
                printf("\n  Szótár megnyitása: még nincs kész.\n");
                dictionary_name = "teszt.szt";   /* ideiglenes, amíg nincs valódi megnyitás */
                break;
            case MENU_NEW:
                printf("\n  Új szótár létrehozása: még nincs kész.\n");
                dictionary_name = "teszt.szt";   /* ideiglenes */
                break;
            case MENU_ADD:
                printf("\n  Szócikk felvétele: még nincs kész.\n");
                break;
            case MENU_EDIT:
                printf("\n  Szócikk módosítása: még nincs kész.\n");
                break;
            case MENU_DELETE:
                printf("\n  Szócikk törlése: még nincs kész.\n");
                break;
            case MENU_SEARCH:
                printf("\n  Keresés: még nincs kész.\n");
                break;
            case MENU_LIST:
                printf("\n  Listázás: még nincs kész.\n");
                break;
            case MENU_SAVE:
                printf("\n  Mentés: még nincs kész.\n");
                break;
            case MENU_EXIT:
                running = 0;
                break;
        }

        if (running) {
            menu_wait_for_enter();
        }
    }


    return 0;
}
