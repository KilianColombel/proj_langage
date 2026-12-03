%option noyywrap prefix="words_"

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser/words/words_parser.h"
#include "parser/parser_text.h"

enum Token {
    NEW_LINE=1,
    WORD,
    ERROR,
};
%}

word        ([ \t]*[a-zE]+)+
blank       [ \t]+
new_line    \r?\n

%%

{blank}     ;
{new_line}  { return NEW_LINE;  }
{word}      { return WORD;      }
.           { return ERROR;     }

%%

ErrorCode load_words( const char *path, Words *words ) {
    enum Token token;
    ErrorCode result = ERROR_NONE;

    FILE *input = fopen( path, "r" );
    if ( input == NULL ) return ERROR_FILE_IO;
    
    *words = (Words) {0};

    yyrestart(input);       // demande à flex de lire dans le fichier input

    while ( ( token = yylex() ) != 0 ) {

        if ( token == NEW_LINE ) continue;
        if ( token != WORD ) {
            result = ERROR_INPUT_SYNTAX;
            break;
        }
        

        // --- on récupère le prochain mot ---

        char *n_word = malloc( sizeof(char) * strlen(yytext) + 1 );
        if( n_word == NULL ) {
            result = ERROR_OUT_OF_MEMORY;
            break; 
        }
        strcpy_no_blanks( n_word, yytext );


        // --- on ajoute le nouveau mot ---

        result = add_word( words, n_word );
        if ( result != ERROR_NONE ) { 
            free(n_word);
            break; 
        }
    }

    if ( ferror(input) ) result = ERROR_FILE_IO;
    fclose(input);
    if ( result != ERROR_NONE ) {
        free_words(words);
        return result;
    }

#ifdef DEBUG
    printf( "\n\nloaded words file : %s :\n", path );
    for ( size_t i = 0; i < words->words_size; i++ ) {
        printf( 
            "[%zu] %s\n",
            i,
            words->items[i]
        );
    }
#endif

    return result;
}
