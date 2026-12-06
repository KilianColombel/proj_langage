#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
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


ErrorCode add_rule( Grammar *gram, char *left, char *right ) {
    if ( !gram || !left || !right ) {
        return ERROR_NULL_POINTER;
    }

    Rule n_rule = {left, right};

    Rule *n_rules = realloc(
        gram->rules,
        ( gram->rules_size + 1 ) * sizeof(Rule)
    );

    if ( n_rules == NULL ) {
        return ERROR_OUT_OF_MEMORY;
    }

    gram->rules = n_rules;
    gram->rules[ gram->rules_size++ ] = n_rule;

    return ERROR_NONE;
}

ErrorCode rm_rule( Grammar *gram, Rule *rule ) {
    if ( !gram || !rule ) {
        return ERROR_NULL_POINTER;
    }

    for ( size_t i = 0; i < gram->rules_size; i++ ) { // chercher la règle
        if ( &gram->rules[i] != rule ) {
            continue;
        }

        free( gram->rules[i].left );
        free( gram->rules[i].right );

        for ( size_t j = i; j + 1 < gram->rules_size; j++ ) { // déplacer les règles suivantes
            gram->rules[j] = gram->rules[ j + 1 ];
        }
        gram->rules_size--;

        return ERROR_NONE;
    }

    return ERROR_RULE_NOT_FOUND;
}

int rule_exists(Grammar *gram, char *left, char *right) {
    for (size_t i = 0; i < gram->rules_size; i++) {
        if (strcmp(gram->rules[i].left,  left ) == 0
         && strcmp(gram->rules[i].right, right) == 0) {
            return 1;
        }
    }

    return 0;
}

int is_unit_rule( Rule *rule ) {
    if ( !rule || !rule->right ) {
        return 0;
    }

    return strlen(rule->right) == 1 && strchr(NON_TERMINALS, rule->right[0]) != NULL;
}

void free_grammar( Grammar *gram ) {
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        free( gram->rules[i].left );
        free( gram->rules[i].right );
    }
    free( gram->rules );
    *gram = (Grammar){0};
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
