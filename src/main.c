#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser/grammars/grammar_parser.h"
#include "parser/words/words_parser.h"
#include "grammars/right_recursive.h"
#include "grammars/chomsky.h"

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

    remove_epsilon( &grammar );
    remove_unit( &grammar );
    remove_useless( &grammar );

    to_right_recursive(&grammar);

    // TODO : Transformer la grammaire en grammaire récursive droite si possible

    Words words;
    if ( load_words( argv[2] , &words ) != ERROR_NONE ) {
        fprintf( stderr, "could not load words file: %s\n", argv[1] );
        return EXIT_FAILURE;
    }

    // TODO : initialiser l'automate NON DETERMINISTE (cf sujet) du langage régulier si il existe

    // TODO : test de chacun des mots de words dans l'automate NON DETERMINISTE.

    // TODO : affichage/output du nouveau fichier

    free_grammar( &grammar );
    free_words( &words );
    return EXIT_SUCCESS;
}
