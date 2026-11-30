#ifndef STRING_HELPER
#define STRING_HELPER

#include <string.h>
#include "../data_structures.h"

typedef LIST(char) string_t;

#define to_string(start, length) (string_t) {                                                                          \
    .data = start,                                                                                                     \
    .count = length,                                                                                                   \
    .capacity = 0                                                                                                      \
}

#define string_from_cstr(cstr) to_string(cstr, strlen(cstr))

#define NULL_STRING to_string(NULL, 0);

#define string_for(line, element) for (char element = *(line); element; element = *(++(line)))

#define string_append(buffer, alpha) do { *((*(buffer))++) = (alpha); } while (0)

void string_extend(char **buffer, char *source);

size_t strcnt(char *line, char target);

#endif
