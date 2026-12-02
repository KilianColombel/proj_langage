%option noyywrap prefix="words_"

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "words/parser/words_parser.h"

enum Token {
    NEW_LINE=1,
    WORD,
    ERROR,
};
%}

word        [Ea-z]+
blank       [ \t]+
new_line    \r?\n

%%

{blank}     ;
{new_line}  { return NEW_LINE;  }
{word}      { return WORD;      }
.           { return ERROR;     }

%%

ErrorCode load_words( const char *path, Words *words ) {
    int token = yylex();
    ErrorCode result = ERROR_NONE;

    FILE *input = fopen( path, "r" );
    if ( input == NULL ) return ERROR_FILE_IO;
    
    *words = (Words) {0};

    yyrestart(input);       // demande à flex de lire dans le fichier input

    while ( token != 0 ) {
        
    }

#ifdef DEBUG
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
