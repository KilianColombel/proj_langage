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
} Rule;

typedef struct {
    char *terminals;
    char *non_terminals;
    char start;

    Rule *rules;
    size_t rules_size;
} Grammar;

// Verifie si la gramaire est bien construite
ErrorCode validate_grammar( Grammar *gram );

// Verifie si la chaine term appartient au terminaux
ErrorCode validate_terminals(char *term);
// Verifie si la chaine n_term appartient au non termiaux
ErrorCode validate_non_terminals(char *n_term);
// Verifie si le symbole de debut est bien le bon
ErrorCode validate_start_symbol(char start);

ErrorCode is_terminal( char c );
ErrorCode is_terminal_production( Rule *prod );

ErrorCode is_type_3( Grammar *gram );
ErrorCode is_type_2( Grammar *gram );
ErrorCode is_type_1( Grammar *gram );
// Regarde si la grammaire est conformer au regles enoncé dans le sujet (recursive droite)
ErrorCode is_right_recursive( Grammar *gram );

void print_grammar( Grammar *gram );

#endif
