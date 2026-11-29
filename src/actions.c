#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Így kellett includolnom mert ha simén  <sys/stat.h> -t tettem windowson nem működött*/
#ifdef _WIN32
#include <direct.h>
#define MAKE_DIRECTORY(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MAKE_DIRECTORY(path) mkdir(path, 0755)
#endif
/* ----------------------- */

#include "actions.h"
#include "file.h"
#include "input.h"
#include "memory.h"
#include "debugmalloc.h"


/* Kiírja a kérdést, és beolvas egy sort. NULL-t ad, ha vége a bemenetnek. */
static char *prompt(const char *question)
{
    printf("%s", question);
    fflush(stdout);
    return read_line();
}

/* Egy üres, lefoglalt szöveget ad vissza. */
static char *empty_string(void)
{
    char *text = safe_malloc(1);

    text[0] = '\0';
    return text;
}

/* Felszabadít egy count elemű, lefoglalt szövegeket tartalmazó tömböt. */
static void free_strings(char **strings, int count)
{
    for (int i = 0; i < count; i++)
    {
        free(strings[i]);
    }
    free(strings);
}

static int file_exists(const char *file_name)
{
    FILE *fp = fopen(file_name, "r");

    if (fp == NULL)
    {
        return 0;
    }
    fclose(fp);
    return 1;
}

/* Számot kér 1 és max között. A 0-tól induló sorszámot adja vissza,
   -1-et hibás vagy üres bevitelnél (és ha vége a bemenetnek). */
static int ask_choice(const char *question, int max)
{
    char *line = prompt(question);

    if (line == NULL)
    {
        return -1;
    }

    int number = 0;

    if (sscanf(line, "%d", &number) != 1 || number < 1 || number > max)
    {
        printf("  Értelmes számot adj meg!\n");
        free(line);
        return -1;
    }

    free(line);
    return number - 1;
}

static int ask_language(const Dictionary *dict)
{
    for (int i = 0; i < dict->language_count; i++)
    {
        printf("    [%d]  %s\n", i + 1, dict->language_names[i]);
    }

    return ask_choice("  Melyik nyelven keresel (szám): ", dict->language_count);
}

/* A beírt névből elkészíti a fájl elérési útját: szotarak/<név>.txt
   (ha a név már .txt-re végződik, nem teszi hozzá újra). A hívó szabadítja fel. */
static char *build_path(const char *name)
{
    size_t name_length = strlen(name);
    size_t extension_length = strlen(DICTIONARY_EXT);
    int has_extension = name_length > extension_length && strcmp(name + name_length - extension_length, DICTIONARY_EXT) == 0;

    size_t size = strlen(DICTIONARY_DIR) + 1 + name_length + extension_length + 1;
    char *path = safe_malloc(size);
    snprintf(path, size, "%s/%s%s", DICTIONARY_DIR, name, has_extension ? "" : DICTIONARY_EXT);
    return path;
}

/* Bekér egy szótárnevet, és visszaadja a hozzá tartozó elérési utat.
   NULL-t ad (és közli az okot), ha nincs név vagy a név érvénytelen. */
static char *read_dictionary_path(const char *question)
{
    char *name = prompt(question);

    if (name == NULL || name[0] == '\0')
    {
        printf("  Nincs fájlnév, a művelet megszakadt.\n");
        free(name);
        return NULL;
    }
    if (strchr(name, '/') != NULL || strchr(name, '\\') != NULL)
    {
        printf("  A fájlnév nem tartalmazhat per- vagy visszaper jelet.\n");
        free(name);
        return NULL;
    }

    char *path = build_path(name);
    free(name);
    return path;
}

/* Mentetlen változásoknál megkérdezi, mentsen-e. Igaz (1), ha a művelet mehet tovább,
   0, ha megszakad. A bemenet vége "nem"-nek számít, különben nem lehetne kilépni. */
static int confirm_unsaved(Dictionary *dict)
{
    if (!dict->modified)
    {
        return 1;
    }

    while (1)
    {
        char *answer = prompt("\n  Mentetlen változtatások vannak. Mentsem? (i = igen, n = nem, m = mégse): ");
        int result = -1; /* -1: újra kérdezünk */

        if (answer == NULL || strcmp(answer, "n") == 0)
        {
            result = 1;
        }
        else if (strcmp(answer, "m") == 0)
        {
            result = 0;
        }
        else if (strcmp(answer, "i") == 0)
        {
            if (dictionary_save(dict))
            {
                dict->modified = 0;
                printf("  Mentve: %s\n", dictionary_display_name(dict->file_name));
                result = 1;
            }
            else
            {
                printf("  Hiba: a fájl nem írható, a változások a memóriában megmaradtak.\n");
                result = 0;
            }
        }
        else
        {
            printf("  Kérlek i, n vagy m betűt írj.\n");
        }
        free(answer);

        if (result != -1)
        {
            return result;
        }
    }
}

/* Igaz, ha a name már szerepel a names tömb első count eleme között. */
static int contains_name(char **names, int count, const char *name)
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(names[i], name) == 0)
        {
            return 1;
        }
    }
    return 0;
}

/* Egyenként bekéri a nyelvek nevét, üres sor zárja a felsorolást (legalább kettő kell).
   Visszaadja a neveket (a hívó szabadítja fel), a darabszámot a *count-ba írja.
   NULL-t ad, ha megszakadt a bevitel. */
static char **read_language_names(int *count)
{
    char **names = NULL;
    int n = 0;

    while (1)
    {
        char *name = prompt("  Nyelv neve (üres sor = vége): ");

        if (name == NULL)
        {
            free_strings(names, n);
            return NULL;
        }

        if (name[0] == '\0')
        {
            free(name);
            if (n >= 2)
            {
                break;
            }
            printf("  Legalább két nyelv kell, adj meg még egyet.\n");
        }
        else if (strchr(name, '\t') != NULL)
        {
            printf("  A nyelv neve nem tartalmazhat tabulátort.\n");
            free(name);
        }
        else if (contains_name(names, n, name))
        {
            printf("  Ez a nyelv már szerepel, adj meg másikat.\n");
            free(name);
        }
        else
        {
            names = safe_realloc(names, (n + 1) * sizeof(char *));
            names[n] = name;
            n++;
        }
    }

    *count = n;
    return names;
}

/* Bekér egy kifejezést az adott nyelvhez; tabulátor esetén újra kéri.
   Üres szöveget ad, ha nincs fordítás (vagy vége a bemenetnek). */
static char *ask_phrase(const char *language_name)
{
    while (1)
    {
        printf("  %s: ", language_name);
        fflush(stdout);
        char *text = read_line();

        if (text == NULL)
        {
            return empty_string();
        }
        if (strchr(text, '\t') == NULL)
        {
            return text;
        }
        printf("  A kifejezés nem tartalmazhat tabulátort, kérlek írd be újra.\n");
        free(text);
    }
}

void action_open(Dictionary *dict, int *is_open)
{
    if (*is_open && !confirm_unsaved(dict))
    {
        return;
    }

    int count = 0;
    char **names = dictionary_list_files(DICTIONARY_DIR, &count);

    if (count == 0)
    {
        printf("  Nincs elérhető szótár. Hozz létre egyet az új szótár menüponttal.\n");
        return;
    }

    printf("\n  Elérhető szótárak:\n");
    for (int i = 0; i < count; i++)
    {
        printf("    [%d]  %s\n", i + 1, names[i]);
    }

    int choice = ask_choice("  Melyiket nyitod meg (szám): ", count);

    if (choice == -1)
    {
        free_strings(names, count);
        return;
    }

    char *file_name = build_path(names[choice]);
    free_strings(names, count);

    Dictionary loaded;
    if (dictionary_load(file_name, &loaded))
    {
        if (*is_open)
        {
            dictionary_free(dict); /* a korábbi szótár csak sikeres betöltés után záródik be */
        }
        *dict = loaded;
        *is_open = 1;

        printf("\n  Megnyitva: %s\n  Nyelvek: ", dictionary_display_name(dict->file_name));
        for (int i = 0; i < dict->language_count; i++)
        {
            printf("%s%s", i > 0 ? ", " : "", dict->language_names[i]);
        }
        printf("\n  Szócikkek száma: %d\n", dictionary_entry_count(dict));
    }
    free(file_name);
}

void action_new(Dictionary *dict, int *is_open)
{
    if (*is_open && !confirm_unsaved(dict))
    {
        return;
    }

    char *file_name = read_dictionary_path("\n  Az új szótár neve: ");
    if (file_name == NULL)
    {
        return;
    }

    if (file_exists(file_name))
    {
        printf("  Hiba: a(z) %s fájl már létezik, nem írom felül.\n", file_name);
        free(file_name);
        return;
    }

    int language_count = 0;
    char **names = read_language_names(&language_count);
    if (names == NULL)
    {
        printf("  A bevitel megszakadt, nem jött létre szótár.\n");
        free(file_name);
        return;
    }

    Dictionary created = dictionary_create(file_name, names, language_count);
    free_strings(names, language_count);
    free(file_name);

    MAKE_DIRECTORY(DICTIONARY_DIR); /* ha a mappa még nincs meg, létrehozza (ha megvan, nem baj) */

    if (!dictionary_save(&created))
    {
        printf("  Hiba: a fájl nem hozható létre.\n");
        dictionary_free(&created);
        return;
    }

    if (*is_open)
    {
        dictionary_free(dict);
    }
    *dict = created;
    *is_open = 1;
    printf("  Az új szótár létrejött és meg van nyitva: %s\n", dictionary_display_name(dict->file_name));
}

void action_add(Dictionary *dict)
{
    int count = dict->language_count;
    char **answers = safe_malloc(count * sizeof(char *));
    int any_filled = 0;

    printf("\n");
    for (int i = 0; i < count; i++)
    {
        answers[i] = ask_phrase(dict->language_names[i]);
        if (answers[i][0] != '\0')
        {
            any_filled = 1;
        }
    }

    if (!any_filled)
    {
        printf("  Egyik nyelvhez sem adtál meg kifejezést, ezért nem jött létre szócikk.\n");
    }
    else
    {
        Entry *entry = entry_add(dict);
        for (int i = 0; i < count; i++)
        {
            if (answers[i][0] != '\0')
            {
                translation_set(entry, i, answers[i]);
            }
        }
        printf("  A szócikk felvéve.\n");
    }
    free_strings(answers, count);
}

void action_list(const Dictionary *dict)
{
    printf("\n");
    dictionary_print(dict);
}

void action_save(Dictionary *dict)
{
    if (dictionary_save(dict))
    {
        dict->modified = 0;
        printf("\n  Mentve: %s\n", dictionary_display_name(dict->file_name));
    }
    else
    {
        printf("\n  Hiba: a fájl nem írható, a változások a memóriában megmaradtak.\n");
    }
}

int action_exit(Dictionary *dict, int is_open)
{
    if (!is_open)
    {
        return 1;
    }
    return confirm_unsaved(dict);
}

static int ask_yes_no(const char *question)
{
    char *sor = prompt(question);

    if (sor != NULL && strcmp(sor, "i") == 0)
    {
        free(sor);
        return 1;
    }

    free(sor);
    return 0;
}

void action_delete(Dictionary *dict)
{
    int nyelv = ask_language(dict);

    if (nyelv == -1)
    {
        return;
    }

    char *szo = prompt("  Add meg a keresett szót: ");

    if (szo == NULL || szo[0] == '\0')
    {
        free(szo);
        return;
    }

    Entry *entry = entry_find(dict, nyelv, szo);

    free(szo);

    if (entry == NULL)
    {
        printf("  Nincs találat.\n");
        return;
    }

    printf("\n  Találat:\n");
    entry_print(dict, entry);
    printf("\n");

    int yes_no = ask_yes_no("  Biztosan törli? (i/n): ");

    if (yes_no)
    {
        entry_remove(dict, entry);
        printf("  A szócikk sikeresen törölve.\n");
    }
}

void action_search(const Dictionary *dict)
{
    char *szo = prompt("  Add meg a keresett kifejezést: ");

    if (szo == NULL || szo[0] == '\0')
    {
        free(szo);
        return;
    }

    printf("\n");

    int talalat = 0;

    for (const Entry *entry = dict->first; entry != NULL; entry = entry->next)
    {
        if (entry_matches_any(dict, entry, szo))
        {
            if (talalat > 0)
            {
                printf("\n");
            }

            printf("  %d. találat:\n", talalat + 1);
            entry_print(dict, entry);
            talalat++;
        }
    }

    free(szo);

    if (talalat == 0)
    {
        printf("  Nincs találat.\n");
    }
}

void action_edit(Dictionary *dict)
{
    int nyelv = ask_language(dict);

    if (nyelv == -1)
    {
        return;
    }

    char *szo = prompt("  Add meg a módosítandó szót: ");

    if (szo == NULL || szo[0] == '\0')
    {
        free(szo);
        return;
    }

    Entry *entry = entry_find(dict, nyelv, szo);

    free(szo);

    if (entry == NULL)
    {
        printf("  Nincs találat.\n");
        return;
    }

    int valtozott = 0;

    printf("\n");

    for (int i = 0; i < dict->language_count; i++)
    {
        printf("  %s (jelenleg: %s)\n", dict->language_names[i],
               entry->translations[i] != NULL ? entry->translations[i] : "-");

        char *uj = ask_phrase("új érték (Enter = változatlan)");

        if (uj[0] != '\0')
        {
            translation_set(entry, i, uj); /* másolatot készít, a régit felszabadítja */
            valtozott = 1;
        }

        free(uj); /* a translation_set másolt, ezért mindig fel kell szabadítani */
    }

    if (valtozott)
    {
        dict->modified = 1;
        printf("\n  A szócikk módosítva.\n");
    }
    else
    {
        printf("\n  Nem történt változás.\n");
    }
}
