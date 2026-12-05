#include <stdlib.h>
#include <stdio.h>
#include "words_parser.h"

ErrorCode add_word( Words *words, char *n_word ) {
    char **n_items = realloc(
        words->items,
        ( words->words_size + 1 ) * sizeof(*n_items)
    );

    if ( n_items == NULL ) {
        return ERROR_OUT_OF_MEMORY;
    }

    words->items = n_items;
    words->items[ words->words_size++ ] = n_word;

    return ERROR_NONE;
}

void free_words( Words *words ) {
    for ( size_t i = 0; i < words->words_size; i++ ) {
        free( words->items[i] );
    }
    free( words->items );
    *words = (Words){0};
}
