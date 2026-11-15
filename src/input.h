#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>

/* Beolvas egy teljes sort a megadott folyamból, tetszőleges hosszúságút. A sorvéget (\n) levágja.
   A visszaadott szöveget a hívó szabadítja fel (free). NULL-t ad, ha nem volt több adat. */
char *read_line_from(FILE *stream);

/* Ugyanez a billentyűzetről (stdin). */
char *read_line(void);

#endif
