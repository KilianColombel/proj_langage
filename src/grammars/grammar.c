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

int is_terminal( char c ) {
    if ( strchr( TERMINALS, c ) ) {
        return 1;
    }
    if ( c == EPSILON ) return 1;

    return 0;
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

ErrorCode update_non_terminals( Grammar *gram ) {
    ErrorCode result = ERROR_NONE;

    int used[26] = {0};
    used[ gram->start - 'A' ] = 1; // on conserve toujours l'axiome


    // --- repérage des règles X -> ... ---
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        Rule *rule  = &gram->rules[i];
        char *left  = rule->left;
        used[ left[0] - 'A' ] = 1;
    }

    // --- suppression des symboles non repérés ---
    size_t index = 0;
    for ( int i = 0; i < 26; i++ ) {
        if ( used[i] ) {
            char new_char = 'A' + i;
            gram->non_terminals[ index ] = new_char;
            index++;
        }
    }
    gram->non_terminals[index] = '\0';

    return result;
}

ErrorCode rm_rule( Grammar *gram, Rule *rule ) {
    if ( !gram || !rule ) {
        return ERROR_NULL_POINTER;
    }

    // --- on cherche la règle à supprimer ---
    for ( size_t i = 0; i < gram->rules_size; i++ ) { 
        Rule *tmp_rule  = &gram->rules[i];
        
        if ( tmp_rule != rule ) continue;
        
        char *left  = tmp_rule->left;
        char *right = tmp_rule->right;

        free( left );
        free( right );

        // --- on déplace les règles suivantes ---
        for ( size_t j = i; j + 1 < gram->rules_size; j++ ) { 
            gram->rules[j] = gram->rules[ j + 1 ];
        }
        gram->rules_size--;
        
        update_non_terminals( gram );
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
