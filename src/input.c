#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "input.h"
#include "memory.h"
#include "debugmalloc.h"

#define INITIAL_CAPACITY 64

char *read_line_from(FILE *stream)
{
    size_t capacity = INITIAL_CAPACITY;
    size_t length = 0;
    char *line = safe_malloc(capacity);

    line[0] = '\0';
    while (fgets(line + length, (int)(capacity - length), stream) != NULL)
    {
        length += strlen(line + length);
        if (length > 0 && line[length - 1] == '\n')
        {
            line[length - 1] = '\0';
            return line; /* megvan a teljes sor */
        }
        if (length + 1 >= capacity)
        { /* megtelt a puffer, a sor még nem ért véget */
            capacity *= 2;
            line = safe_realloc(line, capacity);
        }
    }

    if (length == 0)
    { /* nem volt több adat */
        free(line);
        return NULL;
    }
    return line; /* utolsó sor sorvég nélkül */
}

char *read_line(void)
{
    return read_line_from(stdin);
}
