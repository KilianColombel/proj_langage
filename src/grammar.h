#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <stddef.h>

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

int validate_grammar(Grammar *gram);

int validate_terminals(Grammar *gram);
int validate_non_terminals(Grammar *gram);
int validate_start_symbol(Grammar *gram);
int validate_productions(Grammar *gram);

int is_terminal(Grammar *gram);
int is_terminal_production(Grammar *gram);

int is_type_3(Grammar *gram);
int is_type_2(Grammar *gram);
int is_type_1(Grammar *gram);

#endif
