#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <stddef.h>
#include "errors.h"

#define TERMINALS "abcdefghijklmnopqrstuvwxyz"
#define NON_TERMINALS "ABCDFGHIJKLMNOPQRSTUVWXYZ"
#define START_SYMBOL 'S'
#define EPSILON 'E'

typedef struct {
    char *left;
    char *right;
} Production;

typedef struct {
    char *terminals;
    char *non_terminals;
    char start;

    Production *productions;
    size_t production_count;
} Grammar;

// Verifie si la gramaire est bien construite
ErrorCode validate_grammar( Grammar *gram );

// Verifie si la chaine term appartient au terminaux
ErrorCode validate_terminals(char *term);
// Verifie si la chaine n_term appartient au non termiaux
ErrorCode validate_non_terminals(char *n_term);
// Verifie si le symbole de debut est bien le bon
ErrorCode validate_start_symbol(char start);

ErrorCode is_terminal( Grammar *gram );
ErrorCode is_terminal_production( Grammar *gram );

ErrorCode is_type_3( Grammar *gram );
ErrorCode is_type_2( Grammar *gram );
ErrorCode is_type_1( Grammar *gram );

#endif
