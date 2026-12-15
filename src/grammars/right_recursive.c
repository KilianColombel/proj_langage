#include <string.h>

#include "right_recursive.h"

ErrorCode is_right_recursive( Grammar *gram ) {
    /* --- Initialisation des variable de verification --- */
    bool E_present = false;
    bool S_present = false;

    /* --- Parcours de tout la grammaire ligne par ligne --- */
    for ( size_t i = 0; i < gram->rules_size; i++ ) {

        /* --- Verification des epsilon --- */

        // CAS S -> E   | permet de validé la presence du mots null 
        if ((!strcmp(gram->rules[i].left, "S") && !strcmp(gram->rules[i].right, "E"))) E_present = true;

        // CAS X -> S   | permet de validé la presence de l'axiome dans la partie droite
        if (strchr(gram->rules[i].right, 'S')) S_present = true;

        // Verification final de la regle
        if (E_present == true && S_present == true) return ERROR_GRAMMAR_RR;


        /* --- Verification partie gauche --- */
        if (strlen(gram->rules[i].left) != 1 || !strchr(NON_TERMINALS, gram->rules[i].left[0])) return ERROR_GRAMMAR_RR;
          
        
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
        
    }
    return ERROR_NONE;
}


LinearCode get_linearity_type3( Grammar *gram ) {

    // Stocker la linearité de la grammaire a un instant T
    LinearCode actual_linearity = LINEAR_NONE;

    /* --- Parcours de tout la grammaire ligne par ligne --- */
    for ( size_t i = 0; i < gram->rules_size; i++ ) {

        // Initialisation des variable
        size_t x = 0;
        size_t y = 0;

        ///* ---- Verification des cas neutre (LINEAR_BOTH) ---- *///

        // CAS X -> E 
        if (!strcmp(gram->rules[i].right, "E")) {
            if (actual_linearity == LINEAR_NONE) actual_linearity = LINEAR_BOTH;
        }
        
        // CAS X -> a, X -> abc  |  a, b, c ∈ ∑ 
        else if (strspn(gram->rules[i].right, TERMINALS) == strlen(gram->rules[i].right)) {
            if (actual_linearity == LINEAR_NONE) actual_linearity = LINEAR_BOTH;
        }

        // CAS X -> Y  |  Y ∈ V
        else if (strchr(NON_TERMINALS, gram->rules[i].right[0]) && strlen(gram->rules[i].right) == 1) {
            if (actual_linearity == LINEAR_NONE) actual_linearity = LINEAR_BOTH;
        }

        ///* ---- Verification des cas droit (LINEAR_RIGHT) ---- *///

        // CAS X -> aY, X -> abY   |   a, b ∈ ∑ et Y ∈ V
        else if (
            (x = strspn(gram->rules[i].right, TERMINALS))
            && x >= 1 
            && (y = strspn(gram->rules[i].right + x, NON_TERMINALS)) 
            && y == 1
            && (x + y == strlen(gram->rules[i].right))
        ) {
            if (actual_linearity == LINEAR_NONE) actual_linearity = LINEAR_RIGHT;
            else if (actual_linearity == LINEAR_BOTH) actual_linearity = LINEAR_RIGHT;
            else if (actual_linearity == LINEAR_LEFT) return LINEAR_NONE;
        }
        
        ///* ---- Verification des cas gauche (LINEAR_LEFT) ---- *///

        // CAS X -> Ya, X -> Yab   |   a, b ∈ ∑ et Y ∈ V
        else if (
            (x = strspn(gram->rules[i].right, NON_TERMINALS)) 
            && x == 1
            && (y = strspn(gram->rules[i].right + x, TERMINALS)) 
            && y >= 1  
            && (x + y == strlen(gram->rules[i].right))
        ) {
            if (actual_linearity == LINEAR_NONE) actual_linearity = LINEAR_LEFT;
            else if (actual_linearity == LINEAR_BOTH) actual_linearity = LINEAR_LEFT;
            else if (actual_linearity == LINEAR_RIGHT) return LINEAR_NONE;
        }

        ///* ---- La regle ne comport aucun des cas  ---- *///
        else {
            return LINEAR_NONE;
        }
    }
    return actual_linearity;
}

