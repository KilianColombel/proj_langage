#include "grammar.h"
#include <string.h>
#include <stdbool.h>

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

ErrorCode is_right_recursive( Grammar *gram ) {
    /* --- Initialisation des variable de verification --- */
    bool E_present = false;
    bool S_present = false;

    int cmpt_term_left = 0;

    int cmpt_term_right = 0;
    int cmpt_n_term_right = 0;

    /* --- Parcours de tout la grammaire ligne par ligne --- */
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        int x = 0;

        /* --- Verification des epsilon --- */
        // le '!' sert a car strcmp renvoie 0 quand il est vrai
        if ((!strcmp(gram->rules[i].left, "S") && !strcmp(gram->rules[i].right, "E"))) E_present = true;

        /* --- Verification partie gauche --- */
        if (strlen(gram->rules[i].left) != 1 || !strchr(NON_TERMINALS, gram->rules[i].left[0])) return ERROR_GRAMMAR_RR;

        /* --- Verification des epsilon --- */
        if (gram->rules[i].right[x] == 'S') S_present = true;
            
        /* --- Verification partie droit --- */
        if (strlen(gram->rules[i].right) > 2 || strlen(gram->rules[i].right) == 0 ) return ERROR_GRAMMAR_RR;

        // CAS X -> YZ  |  Y,Z ∈ V
        if (
            strchr(NON_TERMINALS, gram->rules[i].right[0]) 
            && strchr(NON_TERMINALS, gram->rules[i].right[1]) 
            && gram->rules[i].right[1] != '\0'
        ) return ERROR_GRAMMAR_RR;

        // CAS X -> ab  |  a,b ∈ ∑
        if (
            strchr(TERMINALS, gram->rules[i].right[0]) 
            && strchr(TERMINALS, gram->rules[i].right[1]) 
            && gram->rules[i].right[1] != '\0'
        ) return ERROR_GRAMMAR_RR;

        // CAS X -> Y   |  Y ∈ V
        if (
            strchr(NON_TERMINALS, gram->rules[i].right[0]) 
            && gram->rules[i].right[1] == '\0'
        ) return ERROR_GRAMMAR_RR;

        // CAS X -> Ya  |  Y ∈ V et a ∈ ∑
        if (
            strchr(NON_TERMINALS, gram->rules[i].right[0]) 
            && strchr(TERMINALS, gram->rules[i].right[1]) 
            && gram->rules[i].right[1] != '\0'
        ) return ERROR_GRAMMAR_RR;

        // CAS X -> aE  ou X -> YE  |  a ∈ ∑ et Y ∈ V
        if (
            (strchr(NON_TERMINALS, gram->rules[i].right[0]) || strchr(TERMINALS, gram->rules[i].right[0])) 
            && gram->rules[i].right[1] == 'E' 
            && gram->rules[i].right[1] != '\0'
        ) return ERROR_GRAMMAR_RR;

        // CAS X -> Ea  ou X -> EY  |  a ∈ ∑ et Y ∈ V
        if (
            gram->rules[i].right[0] == 'E' 
            && (strchr(NON_TERMINALS, gram->rules[i].right[1]) || strchr(TERMINALS, gram->rules[i].right[1])) 
            && gram->rules[i].right[1] != '\0'
        ) return ERROR_GRAMMAR_RR;

        // CAS X -> EE 
        if (
            gram->rules[i].right[0] == 'E' 
            && gram->rules[i].right[1] == 'E'   
            && gram->rules[i].right[1] != '\0'
        ) return ERROR_GRAMMAR_RR;

        // CAS X -> E  ou X -> _
        if (
            (strcmp(gram->rules[i].left, "S") && !strcmp(gram->rules[i].right, "E"))
            || gram->rules[i].right[0] == '\0'
        ) return ERROR_GRAMMAR_RR;

        /* --- Verification des epsilon --- */
        if (E_present == true && S_present == true) return ERROR_GRAMMAR_RR;
        
    }
    return ERROR_NONE;
}
