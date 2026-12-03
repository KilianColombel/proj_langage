#include <stdio.h>
#include <stdlib.h>

#include "parser/grammars/grammar_parser.h"
#include "parser/words/words_parser.h"

int main( int argc , char **argv )
{
    if ( argc != 3 ) {
        fprintf( stderr, "hint: try %s <grammar-file> <words-file>\n", argv[0] );
        return EXIT_FAILURE;
    }

    Grammar grammar;
    if ( load_grammar( argv[1] , &grammar ) != ERROR_NONE ) {
        fprintf( stderr, "could not load grammar file: %s\n", argv[1] );
        return EXIT_FAILURE;
    }
    printf( "grammar was successfully loaded\n" );

    Words words;
    if ( load_words( argv[2] , &words ) != ERROR_NONE ) {
        fprintf( stderr, "could not load words file: %s\n", argv[1] );
        return EXIT_FAILURE;
    }
    printf( "words file was successfully loaded\n" );

    free_grammar( &grammar );
    free_words( &words );
    return EXIT_SUCCESS;
}
