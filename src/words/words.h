#ifndef WORDS_H
#define WORDS_H

#include <stddef.h>
#include "errors.h"

typedef struct {
    char **items;
    size_t words_size;
} Words;

void print_words( Words *words);

#endif
