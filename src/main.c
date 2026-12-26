#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser/grammars/grammar_parser.h"
#include "parser/words/words_parser.h"
#include "grammars/right_recursive.h"
#include "grammars/chomsky.h"
#include "automata/automata.h"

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
    Automata automate = {0};
    grammar_into_automata(&grammar, &automate);
    automata_to_dot(&automate);
    
    Words words;
    if ( load_words( argv[2] , &words ) != ERROR_NONE ) {
        fprintf( stderr, "could not load words file: %s\n", argv[1] );
        return EXIT_FAILURE;
    }

    for ( size_t i = 0; i < words.words_size; i++ ) {
        word_recognizer( &automate, words.items[i] );
    }

    // TODO : affichage/output du nouveau fichier

    free_grammar( &grammar );
    free_words( &words );
    return EXIT_SUCCESS;
}
