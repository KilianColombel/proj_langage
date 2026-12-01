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

ErrorCode validate_grammar( Grammar *gram );

ErrorCode validate_terminals( Grammar *gram );
ErrorCode validate_non_terminals( Grammar *gram );
ErrorCode validate_start_symbol( Grammar *gram );
ErrorCode validate_productions( Grammar *gram );

ErrorCode is_terminal( Grammar *gram );
ErrorCode is_terminal_production( Grammar *gram );

ErrorCode is_type_3( Grammar *gram );
ErrorCode is_type_2( Grammar *gram );
ErrorCode is_type_1( Grammar *gram );

#endif
