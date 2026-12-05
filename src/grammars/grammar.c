#include <string.h>
#include <stdio.h>
#include "grammar.h"

ErrorCode validate_terminals(char *term) {
    int i = 0;
    while (term[i] != '\0') {
        if (!strchr(TERMINALS, term[i])) {
            return ERROR_NOT_TERMINAL;
        }
        i++;
    }
    return ERROR_NONE;
}

ErrorCode validate_non_terminals(char *n_term) {
    int i = 0;
    while (n_term[i] != '\0') {
        if (!strchr(NON_TERMINALS, n_term[i])) {
            return ERROR_NOT_NON_TERMINAL;
        }
        i++;
    }
    return ERROR_NONE;
}

ErrorCode validate_start_symbol(char start) {
    if (start != START_SYMBOL) {
        return ERROR_START;
    }
    return ERROR_NONE;
}

ErrorCode validate_grammar(Grammar *gram) {
    ErrorCode err = validate_terminals(gram->terminals);
    if (err != ERROR_NONE) {
        return err;
    }
    err = validate_non_terminals(gram->non_terminals);
    if (err != ERROR_NONE) {
        return err;
    }
    err = validate_start_symbol(gram->start);
    if (err != ERROR_NONE) {
        return err;
    }
    return ERROR_NONE;
}

void print_grammar( Grammar *gram ) {
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        printf( 
            "rules[%zu]\t: %s -> %s\n",
            i,
            gram->rules[i].left,
            gram->rules[i].right );
    }
    printf( "start\t\t: %c\n",       gram->start         ? gram->start         : '?' );
    printf( "non_terminals\t: %s\n", gram->non_terminals ? gram->non_terminals : "(vide)" );
    printf( "terminals\t: %s\n",     gram->terminals     ? gram->terminals     : "(vide)" );

    printf( "\n" );
}