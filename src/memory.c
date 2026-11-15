#include <stdio.h>
#include <stdlib.h>

#include "memory.h"
#include "debugmalloc.h"

static void memory_error(void)
{
    fprintf(stderr, "Hiba: nincs elég memória!\n");
    exit(1);
}

void *safe_malloc(size_t size)
{
    void *ptr = malloc(size);

    if (ptr == NULL)
    {
        memory_error();
    }
    return ptr;
}

void *safe_realloc(void *ptr, size_t size)
{
    void *bigger = realloc(ptr, size);

    if (bigger == NULL)
    {
        memory_error();
    }
    return bigger;
}
