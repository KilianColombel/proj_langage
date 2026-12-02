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

ErrorCode validate_grammar( Grammar *gram );

ErrorCode validate_terminals( char *terms );
ErrorCode validate_non_terminals( char *nterms );
ErrorCode validate_start_symbol( char s );
ErrorCode validate_rule( Rule *rule );

ErrorCode is_terminal( char c );
ErrorCode is_terminal_production( Rule *prod );

ErrorCode is_type_3( Grammar *gram );
ErrorCode is_type_2( Grammar *gram );
ErrorCode is_type_1( Grammar *gram );

void print_grammar( Grammar *gram );

#endif
