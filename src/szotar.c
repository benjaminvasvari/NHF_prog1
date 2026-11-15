#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "szotar.h"
#include "memory.h"
#include "debugmalloc.h"

/* Belső segédfüggvény: lefoglal és lemásol egy szöveget. A másolatot a hívó szabadítja fel. */
static char *copy_string(const char *text)
{
    char *copy = safe_malloc(strlen(text) + 1); /* +1 a lezáró '\0'-nak */

    strcpy(copy, text);
    return copy;
}

Dictionary dictionary_create(const char *file_name, char **language_names, int language_count)
{
    Dictionary dict;

    dict.file_name = copy_string(file_name);
    dict.language_count = language_count;
    dict.language_names = safe_malloc(language_count * sizeof(char *));
    for (int i = 0; i < language_count; i++)
    {
        dict.language_names[i] = copy_string(language_names[i]);
    }
    dict.first = NULL;
    dict.last = NULL;
    dict.modified = 0;
    return dict;
}

Entry *entry_add(Dictionary *dict)
{
    Entry *entry = safe_malloc(sizeof(Entry));

    entry->translations = safe_malloc(dict->language_count * sizeof(char *));
    for (int i = 0; i < dict->language_count; i++)
    {
        entry->translations[i] = NULL; /* még nincs fordítás */
    }
    entry->next = NULL;

    if (dict->last == NULL)
    {
        dict->first = entry;
    }
    else
    {
        dict->last->next = entry; /* a lista végére fűzzük */
    }
    dict->last = entry;

    dict->modified = 1;
    return entry;
}

void translation_set(Entry *entry, int language_index, const char *text)
{
    free(entry->translations[language_index]); /* a régit felszabadítjuk; free(NULL) nem csinál semmit */
    if (text == NULL)
    {
        entry->translations[language_index] = NULL;
    }
    else
    {
        entry->translations[language_index] = copy_string(text);
    }
}

int dictionary_entry_count(const Dictionary *dict)
{
    int count = 0;

    for (const Entry *entry = dict->first; entry != NULL; entry = entry->next)
    {
        count++;
    }
    return count;
}

void dictionary_print(const Dictionary *dict)
{
    if (dict->first == NULL)
    {
        printf("  A szótár üres.\n");
        return;
    }

    int number = 1;
    for (const Entry *entry = dict->first; entry != NULL; entry = entry->next)
    {
        printf("%d. ", number);
        for (int i = 0; i < dict->language_count; i++)
        {
            if (i > 0)
            {
                printf(" | ");
            }
            printf("%s", entry->translations[i] != NULL ? entry->translations[i] : "-");
        }
        printf("\n");
        number++;
    }
}

void dictionary_free(Dictionary *dict)
{
    Entry *entry = dict->first;

    while (entry != NULL)
    {
        Entry *next = entry->next; /* előbb eltesszük a következőt! */
        for (int i = 0; i < dict->language_count; i++)
        {
            free(entry->translations[i]); /* belülről kifelé: a szövegek */
        }
        free(entry->translations); /* aztán a pointertömb */
        free(entry);               /* végül maga a szócikk */
        entry = next;
    }

    for (int i = 0; i < dict->language_count; i++)
    {
        free(dict->language_names[i]);
    }
    free(dict->language_names);
    free(dict->file_name);

    dict->file_name = NULL;
    dict->language_names = NULL;
    dict->language_count = 0;
    dict->first = NULL;
    dict->last = NULL;
    dict->modified = 0;
}
