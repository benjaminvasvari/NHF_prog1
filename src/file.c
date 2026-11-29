#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "file.h"
#include "input.h"
#include "memory.h"
#include "debugmalloc.h"

/* Egy sort ír ki: a mezők tabulátorral elválasztva; a NULL mező üres. */
static void write_row(FILE *fp, char **fields, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
        {
            fputc('\t', fp);
        }
        if (fields[i] != NULL)
        {
            fputs(fields[i], fp);
        }
    }
    fputc('\n', fp);
}

int dictionary_save(const Dictionary *dict)
{
    FILE *fp = fopen(dict->file_name, "w");

    if (fp == NULL)
    {
        return 0;
    }

    write_row(fp, dict->language_names, dict->language_count);
    for (const Entry *entry = dict->first; entry != NULL; entry = entry->next)
    {
        write_row(fp, entry->translations, dict->language_count);
    }

    if (ferror(fp))
    {
        fclose(fp);
        return 0;
    }
    return fclose(fp) == 0;
}

/* Levágja a sor végéről a Windows-os sorvég maradékát ('\r'). */
static void strip_cr(char *line)
{
    size_t length = strlen(line);

    if (length > 0 && line[length - 1] == '\r')
    {
        line[length - 1] = '\0';
    }
}

/* Megszámolja, hány mezőből áll a tabulátorral tagolt sor. */
static int count_fields(const char *line)
{
    int count = 1;

    for (const char *p = line; *p != '\0'; p++)
    {
        if (*p == '\t')
        {
            count++;
        }
    }
    return count;
}

/* Mezőkre bontja a sort: a tabulátorokat '\0'-ra írja át, és a mezők elejére mutató
   pointereket a fields tömbbe teszi (count_fields darab hely kell). */
static void split_fields(char *line, char **fields)
{
    int index = 0;

    fields[index] = line;
    index++;
    for (char *p = line; *p != '\0'; p++)
    {
        if (*p == '\t')
        {
            *p = '\0';
            fields[index] = p + 1;
            index++;
        }
    }
}

/* Igaz, ha minden nyelvnév nem üres, és nincs két egyforma. */
static int header_valid(char **names, int count)
{
    if (count < 2)
    {
        return 0;
    }
    for (int i = 0; i < count; i++)
    {
        if (names[i][0] == '\0')
        {
            return 0;
        }
        for (int j = 0; j < i; j++)
        {
            if (strcmp(names[i], names[j]) == 0)
            {
                return 0;
            }
        }
    }
    return 1;
}

static int all_empty(char **fields, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (fields[i][0] != '\0')
        {
            return 0;
        }
    }
    return 1;
}

const char *dictionary_display_name(const char *path)
{
    const char *slash = strrchr(path, '/');

    if (slash == NULL)
    {
        return path;
    }
    return slash + 1;
}

/* Egy szócikksort feldolgoz; hibás sornál hibaüzenetet ír és kihagyja. */
static void load_row(Dictionary *dict, char *line, int line_number)
{
    strip_cr(line);
    if (line[0] == '\0')
    {
        return; /* az üres sort csendben kihagyjuk */
    }

    int field_count = count_fields(line);
    if (field_count != dict->language_count)
    {
        printf("  Hiba a(z) %d. sorban: %d mező van %d helyett, a sort kihagyom.\n",
               line_number, field_count, dict->language_count);
        return;
    }

    char **fields = safe_malloc(field_count * sizeof(char *));
    split_fields(line, fields);
    if (all_empty(fields, field_count))
    {
        printf("  Hiba a(z) %d. sorban: minden mező üres, a sort kihagyom.\n", line_number);
    }
    else
    {
        Entry *entry = entry_add(dict);
        for (int i = 0; i < field_count; i++)
        {
            if (fields[i][0] != '\0')
            {
                translation_set(entry, i, fields[i]);
            }
        }
    }
    free(fields);
}

int dictionary_load(const char *file_name, Dictionary *dict)
{
    FILE *fp = fopen(file_name, "r");

    if (fp == NULL)
    {
        printf("  Hiba: a(z) %s fájl nem létezik vagy nem olvasható.\n", file_name);
        return 0;
    }

    char *header = read_line_from(fp);
    if (header == NULL)
    {
        printf("  Hiba: a(z) %s fájl üres.\n", file_name);
        fclose(fp);
        return 0;
    }
    strip_cr(header);

    int language_count = count_fields(header);
    char **names = safe_malloc(language_count * sizeof(char *));
    split_fields(header, names);
    if (!header_valid(names, language_count))
    {
        printf("  Hiba: hibás a fejléc (legalább két, különböző, nem üres nyelvnév kell).\n");
        free(names);
        free(header);
        fclose(fp);
        return 0;
    }

    Dictionary loaded = dictionary_create(file_name, names, language_count);
    free(names);
    free(header);

    int line_number = 1;
    char *line = read_line_from(fp);
    while (line != NULL)
    {
        line_number++;
        load_row(&loaded, line, line_number);
        free(line);
        line = read_line_from(fp);
    }
    fclose(fp);

    loaded.modified = 0;
    *dict = loaded;
    return 1;
}

char **dictionary_list_files(const char *directory, int *count)
{
    *count = 0;

    DIR *dir = opendir(directory);

    if (dir == NULL)
    {
        return NULL;
    }

    char **names = NULL;
    struct dirent *item;

    while ((item = readdir(dir)) != NULL)
    {
        const char *name = item->d_name;
        size_t name_length = strlen(name);
        size_t extension_length = strlen(DICTIONARY_EXT);

        if (name_length > extension_length && strcmp(name + name_length - extension_length, DICTIONARY_EXT) == 0)
        {
            size_t base_length = name_length - extension_length;

            names = safe_realloc(names, (*count + 1) * sizeof(char *));
            names[*count] = safe_malloc(base_length + 1);
            memcpy(names[*count], name, base_length);
            names[*count][base_length] = '\0';
            (*count)++;
        }
    }

    closedir(dir);

    /* ábécésorrend: egyszerű buborékrendezés */
    for (int i = 0; i < *count - 1; i++)
    {
        for (int j = 0; j < *count - 1 - i; j++)
        {
            if (strcmp(names[j], names[j + 1]) > 0)
            {
                char *temp = names[j];
                names[j] = names[j + 1];
                names[j + 1] = temp;
            }
        }
    }

    return names;
}
