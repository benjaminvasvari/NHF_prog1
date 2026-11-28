#include <stdio.h>

#include "actions.h"
#include "menu.h"
#include "szotar.h"
#include "debugmalloc.h"

int main(void)
{
    Dictionary dict;
    int dictionary_open = 0;
    int running = 1;

    while (running)
    {
        menu_print(dictionary_open ? dict.file_name : NULL);
        int choice = menu_read_choice();

        if (!menu_item_available(choice, dictionary_open))
        {
            menu_print_error(choice, dictionary_open);
            menu_wait_for_enter();
            continue;
        }

        menu_print_header(dictionary_open ? dict.file_name : NULL);
        printf("\n");

        switch (choice)
        {
        case MENU_OPEN:
            action_open(&dict, &dictionary_open);
            break;
        case MENU_NEW:
            action_new(&dict, &dictionary_open);
            break;
        case MENU_ADD:
            action_add(&dict);
            break;
        case MENU_EDIT:
            printf("\n  Szócikk módosítása: még nincs kész.\n");
            break;
        case MENU_DELETE:
            action_delete(&dict);
            break;
        case MENU_SEARCH:
            action_search(&dict);
            break;
        case MENU_LIST:
            action_list(&dict);
            break;
        case MENU_SAVE:
            action_save(&dict);
            break;
        case MENU_EXIT:
            if (action_exit(&dict, dictionary_open))
            {
                running = 0;
            }
            break;
        }

        if (running)
        {
            menu_wait_for_enter();
        }
    }

    if (dictionary_open)
    {
        dictionary_free(&dict);
    }
    return 0;
}
