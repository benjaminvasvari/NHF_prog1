#include <stdio.h>
#include <stdlib.h>

#include "menu.h"
#include "file.h"
#include "debugmalloc.h"

#define LINE_WIDTH 40

/* Egy vízszintes vonal a megadott karakterből. */
static void print_line(char c)
{
    for (int i = 0; i < LINE_WIDTH; i++)
    {
        putchar(c);
    }
    putchar('\n');
}

/* Képernyő törlése: Windowson a cls parancs, máshol ANSI escape (és a kurzor a bal felső sarokba). */
static void clear_screen(void)
{
#ifdef _WIN32
    fflush(stdout);
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

void menu_print_header(const char *dictionary_name)
{
    clear_screen();

    print_line('=');
    printf("  SZÓTÁR\n");
    print_line('=');

    if (dictionary_name != NULL)
    {
        printf("  Megnyitott szótár: %s\n", dictionary_display_name(dictionary_name));
    }
    else
    {
        printf("  Nincs megnyitott szótár.\n");
    }
    print_line('-');
}

void menu_print(const char *dictionary_name)
{
    menu_print_header(dictionary_name);

    printf("  Szótár\n");
    printf("    [%d]  Szótár megnyitása\n", MENU_OPEN);
    printf("    [%d]  Új szótár létrehozása\n", MENU_NEW);

    if (dictionary_name != NULL)
    {
        printf("\n  Szócikkek\n");
        printf("    [%d]  Szócikk felvétele\n", MENU_ADD);
        printf("    [%d]  Szócikk módosítása\n", MENU_EDIT);
        printf("    [%d]  Szócikk törlése\n", MENU_DELETE);
        printf("    [%d]  Keresés\n", MENU_SEARCH);
        printf("    [%d]  Összes szócikk listázása\n", MENU_LIST);
        printf("\n  Fájl\n");
        printf("    [%d]  Mentés\n", MENU_SAVE);
    }

    print_line('-');
    printf("    [%d]  Kilépés\n", MENU_EXIT);
    print_line('=');
    printf("  Válassz egy menüpontot (szám): ");
}

int menu_read_choice(void)
{
    char line[100];
    int choice;

    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        return MENU_EXIT;
    }
    if (sscanf(line, "%d", &choice) != 1)
    {
        return -1;
    }
    return choice;
}

int menu_item_available(int choice, int dictionary_open)
{
    if (choice == MENU_EXIT || choice == MENU_OPEN || choice == MENU_NEW)
    {
        return 1;
    }
    return dictionary_open && choice >= MENU_ADD && choice <= MENU_SAVE;
}

void menu_print_error(int choice, int dictionary_open)
{
    if (!dictionary_open && choice >= MENU_ADD && choice <= MENU_SAVE)
    {
        printf("\n  Ez a menüpont csak megnyitott szótárral érhető el.\n"
               "  Előbb nyiss meg egy szótárt, vagy hozz létre egy újat.\n");
    }
    else
    {
        printf("\n  Nincs ilyen menüpont. Számot írj be a menüből.\n");
    }
}

void menu_wait_for_enter(void)
{
    int c;

    printf("\n  Nyomj Entert a folytatáshoz...");
    while ((c = getchar()) != '\n' && c != EOF)
    {
        ;
    }
}
