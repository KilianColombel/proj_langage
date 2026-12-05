#include <stdio.h>
#include "words.h"

void print_words( Words *words ) {
    for ( size_t i = 0; i < words->words_size; i++ ) {
        printf( 
            "words[%zu]\t: %s\n",
            i,
            words->items[i]
        );
    }
    
    printf( "\n" );
}
