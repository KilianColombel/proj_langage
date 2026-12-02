#include <stdlib.h>
#include "grammar_parser.h"

ErrorCode add_rule( Grammar *gram, char *left, char *right ) {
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

void free_grammar( Grammar *gram ) {
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        free( gram->rules[i].left );
        free( gram->rules[i].right );
    }
    free( gram->rules );
    *gram = (Grammar){0};
}
