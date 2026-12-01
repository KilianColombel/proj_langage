%option noyywrap

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/grammar.h"

enum Tokens {
    NEW_LINE=1,
    WORD,
    ARROW,
    OR,
    ERROR,
};
%}

word        [A-Za-z]+
blank       [ \t]+
arrow       "->"
or          "|"
new_line    \n

%%

{blank}     ;
{new_line}  { return NEW_LINE; }
{word}      { return WORD;     }
{arrow}     { return ARROW;    }
{or}        { return OR;       }
.           { return ERROR;    }

%%

int add_rule( Grammar *gram, char *left, char *right ) {
    Rule n_rule = {left, right};

    Rule *n_prod = realloc(
        gram->rules,
        ( gram->rules_size + 1 ) * sizeof(Rule)
    );

    if ( n_prod == NULL ) {
        return 1;
    }

    gram->rules = n_prod;
    gram->rules[gram->rules_size] = n_rule;
    gram->rules_size++;

    return 0;
}

int main(void)
{
    char token;
    Grammar gram = {0};

    while ( ( token = yylex() ) == WORD ) {
        char *left = malloc( sizeof(char) * strlen(yytext) + 1);
        strcpy( left, yytext );

        if ( ( token = yylex() ) != ARROW ) {
            return 1;
        }

        do {
            if ( (token = yylex()) != WORD ) {
                return 1;
            }
            char *n_right = malloc( sizeof(char) * strlen(yytext) + 1);
            strcpy( n_right , yytext );

            char *n_left = malloc( sizeof(char) * strlen(left) + 1 );
            strcpy(n_left, left);

            add_rule( &gram, n_left, n_right );
            
            token = yylex();
            if ( token == NEW_LINE ) {
                break;
            }

        } while ( token == OR );
    }

#ifdef DEBUG
    for ( int i = 0; i < gram.rules_size; i++ ) {
        printf( "%s -> %s\n",
            gram.rules[i].left,
            gram.rules[i].right );
    }
#endif

    return 0;
}

// flex -o grammar_lexer.c src/grammar.l ; cc -DDEBUG grammar_lexer.c -o lexer.exe ; cat gram | ./lexer.exe
