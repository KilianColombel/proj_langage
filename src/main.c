#include <stdio.h>
#include <stdlib.h>

#include "grammars/parser/grammar_parser.h"

int main( int argc , char **argv )
{
    if ( argc != 2 ) {
        fprintf( stderr, "hint: try %s <grammar-file>\n", argv[0] );
        return EXIT_FAILURE;
    }

    Grammar grammar;
    if ( load_grammar( argv[1] , &grammar ) != ERROR_NONE ) {
        fprintf( stderr, "Could not load grammar: %s\n", argv[1] );
        return EXIT_FAILURE;
    }

    printf( "grammar was successfully loaded" );

    free_grammar( &grammar );

    return EXIT_SUCCESS;
}
