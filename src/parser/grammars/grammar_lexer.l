%option noyywrap

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser/grammars/grammar_parser.h"
#include "parser/parser_text.h"

enum Token {
    NEW_LINE=1,
    WORD,
    ARROW,
    OR,
    ERROR,
};
%}

word        ([ \t]*[a-zA-Z]+)+
blank       [ \t]+
arrow       "->"
or          \|
new_line    \r?\n

%%

{blank}     ;
{new_line}  { return NEW_LINE;  }
{word}      { return WORD;      }
{arrow}     { return ARROW;     }
{or}        { return OR;        }
.           { return ERROR;     }

%%

ErrorCode load_grammar(const char *path, Grammar *gram) {
    enum Token token;
    ErrorCode result = ERROR_NONE;

    FILE *input = fopen( path, "r" );
    if ( input == NULL ) return ERROR_FILE_IO;

    *gram = (Grammar) {0};

    yyrestart(input);       // demande à flex de lire dans le fichier input

    while ( ( token = yylex() ) != 0 ) {

        if ( token == NEW_LINE ) continue;
        if ( token != WORD ) {
            result = ERROR_INPUT_SYNTAX;
            break;
        }


        // --- on regarde ce qui est à gauche ---

        char *left = malloc( sizeof(char) * strlen(yytext) + 1);
        if ( left == NULL ) { 
            result = ERROR_OUT_OF_MEMORY;
            break; 
        }
        strcpy_no_blanks( left, yytext );               // TODO : on ne vérifie pas si la règle de gauche contient un terminal ou non

        if ( ( token = yylex() ) != ARROW ) {
            free(left);
            result = ERROR_INPUT_SYNTAX;
            break;                              
        }


        // --- on regarde ce qui est à droite ---

        do { 
            if ( (token = yylex()) != WORD ) { 
                result = ERROR_INPUT_SYNTAX;
                break;
            }


            // --- création du symbole de droite ---

            char *n_right = malloc( sizeof(char) * strlen(yytext) + 1);
            if ( n_right == NULL ) { 
                result = ERROR_OUT_OF_MEMORY; 
                break; 
            }
            strcpy_no_blanks( n_right, yytext );


            // --- duplication du symbole de gauche ---

            char *n_left = malloc( sizeof(char) * strlen(left) + 1 );
            if (n_left == NULL) { 
                free(n_right); 
                result = ERROR_OUT_OF_MEMORY; 
                break; 
            }
            strcpy( n_left, left );


            // --- ajout de la nouvelle règle ---

            result = add_rule( gram, n_left, n_right );
            if ( result != ERROR_NONE ) { 
                free(n_left);
                free(n_right);
                break; 
            }
            
            token = yylex();
            if ( token == NEW_LINE || token == 0 ) break;

        } while ( token == OR );                                // on continue tant qu'on voit des expressions

        free(left);
        
        if ( token != NEW_LINE && token != 0 ) result = ERROR_INPUT_SYNTAX;  // on n'est pas en fin de ligne: erreur
        if ( token == 0 ) break;                                // on n'a plus de token à lire: on quitte
        if ( result != ERROR_NONE ) break;                      // on n'a pas rencontré d'erreur: on continue à lire
    }

    if ( result == ERROR_NONE && token != 0 && token != NEW_LINE ) result = ERROR_INPUT_SYNTAX; // si il reste des trucs à lire: erreur
    if ( ferror(input) ) result = ERROR_FILE_IO;
    fclose(input);
    if ( result != ERROR_NONE ) {
        free_grammar(gram);
        return result;
    }

#ifdef DEBUG
    printf( "\n\nloaded grammar file : %s :\n", path );
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        printf( 
            "[%zu] %s -> %s\n",
            i,
            gram->rules[i].left,
            gram->rules[i].right );
    }
#endif

    return ERROR_NONE;
}

// flex -o grammar_lexer.c src/grammar.l ; cc -DDEBUG grammar_lexer.c -o lexer.exe ; cat gram | ./lexer.exe
