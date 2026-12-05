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
    
    char start = '\0';
    size_t taille_term = 0;
    char *term = NULL;
    size_t taille_n_term = 0;
    char *n_term = NULL;

    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        int x = 0;
        while(gram->rules[i].left[x] != '\0') {
            if (start == '\0' && gram->rules[i].left[x] == 'S') start = gram->rules[i].left[x];

            //     CAS NULL                  AUTRE CAS                                 Verifie qu'il est terminal
            if ((term == NULL || !strchr(term, gram->rules[i].left[x])) && strchr(TERMINALS, gram->rules[i].left[x])) {


                // augmentation de la taille de la liste des terminaux 
                // (passage par une variable temporaire pour géré les erreur)
                char *tmp = realloc(term, taille_term + 2);
                if (tmp == NULL) {
                    free(n_term);
                    free(term);
                    free_grammar(gram);
                    return ERROR_OUT_OF_MEMORY; 
                }


                // Affecation de la nouvelle valeur
                term = tmp;
                term[taille_term] = gram->rules[i].left[x];
                term[taille_term + 1] = '\0';
                taille_term++;

            }


            //           CAS NULL                  AUTRE CAS                                    Verifie qu'il est non terminal
            else if ((n_term == NULL || !strchr(n_term, gram->rules[i].left[x])) && strchr(NON_TERMINALS, gram->rules[i].left[x])) {


                // augmentation de la taille de la liste des terminaux 
                // (passage par une variable temporaire pour géré les erreur)
                char *tmp = realloc(n_term, taille_n_term + 2);
                if (tmp == NULL) {
                    free(term);
                    free(n_term);
                    free_grammar(gram);
                    return ERROR_OUT_OF_MEMORY; 
                }


                // Affecation de la nouvelle valeur
                n_term = tmp;
                n_term[taille_n_term] = gram->rules[i].left[x];
                n_term[taille_n_term + 1] = '\0';
                taille_n_term++;

            }
            x++;

        }
        x = 0;
        while(gram->rules[i].right[x] != '\0') {

            //     CAS NULL                  AUTRE CAS                                 Verifie qu'il est terminal
            if ((term == NULL || !strchr(term, gram->rules[i].right[x])) && strchr(TERMINALS, gram->rules[i].right[x])) {


                // augmentation de la taille de la liste des terminaux 
                // (passage par une variable temporaire pour géré les erreur)
                char *tmp = realloc(term, taille_term + 2);
                if (tmp == NULL) {
                    free(n_term);
                    free(term);
                    free_grammar(gram);
                    return ERROR_OUT_OF_MEMORY; 
                }


                // Affecation de la nouvelle valeur
                term = tmp;
                term[taille_term] = gram->rules[i].right[x];
                term[taille_term + 1] = '\0';
                taille_term++;

            }


            //           CAS NULL                  AUTRE CAS                                    Verifie qu'il est non terminal 
            else if ((n_term == NULL || !strchr(n_term, gram->rules[i].right[x])) && strchr(NON_TERMINALS, gram->rules[i].right[x])) {


                // augmentation de la taille de la liste des terminaux 
                // (passage par une variable temporaire pour géré les erreur)
                char *tmp = realloc(n_term, taille_n_term + 2);
                if (tmp == NULL) {
                    free(term);
                    free(n_term);
                    free_grammar(gram);
                    return ERROR_OUT_OF_MEMORY; 
                }


                // Affecation de la nouvelle valeur
                n_term = tmp;
                n_term[taille_n_term] = gram->rules[i].right[x];
                n_term[taille_n_term + 1] = '\0';
                taille_n_term++;

            }
            x++;
        }
    }
    
    // Ajout des terminaux, non_terminaux, start dans la structure de la gramaire 
    gram->terminals = term;
    gram->non_terminals = n_term;
    gram->start = start;


#ifdef DEBUG
    printf( "\n\nloaded grammar file : %s :\n", path );
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        printf( 
            "[%zu] %s -> %s\n",
            i,
            gram->rules[i].left,
            gram->rules[i].right );
    }
    printf( "\nterminals     : %s\n", gram->terminals     ? gram->terminals     : "(vide)" );
    printf( "non_terminals : %s\n", gram->non_terminals ? gram->non_terminals : "(vide)" );
    printf( "start         : %c\n", gram->start         ? gram->start         : '?' );
#endif

    return ERROR_NONE;
}

// flex -o grammar_lexer.c src/grammar.l ; cc -DDEBUG grammar_lexer.c -o lexer.exe ; cat gram | ./lexer.exe