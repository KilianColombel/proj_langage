#include <stdio.h>
#include <stdlib.h>

#include "parser.h"

int main( int argc , char **argv )
{
    if ( argc != 3 ) {
        fprintf( stderr, "hint: try %s <grammar-file> <words-file>\n", argv[0] );
        return EXIT_FAILURE;
    }

    Grammar grammar;
    Sentence words;

    if ( load_grammar( argv[1] , &grammar ) != ERROR_NONE )
        return EXIT_FAILURE;
    if ( load_words( argv[2] , &words ) != ERROR_NONE ) {
        free_grammar( &grammar );
        return EXIT_FAILURE;
    }

    printf( "grammar was successfully loaded" );

    free_words( &words );
    free_grammar( &grammar );

    return EXIT_SUCCESS;
}
