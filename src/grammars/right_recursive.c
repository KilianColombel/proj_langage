#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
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


// Fonction utilitaire 
char find_non_terminal (char *n_term) {
    for (int x = 0; x < strlen(NON_TERMINALS); x++) {
        if (!strchr(n_term, NON_TERMINALS[x])){
            return NON_TERMINALS[x];
        }
    }
    return '\0';
}

ErrorCode from_left_to_right_lineare( Grammar *gram ) {

    /* Initialisation */
    char *left = NULL;
    char *right = NULL;


    /* ---- Selection du non terminal pour S_f ---- */
    char S_f = find_non_terminal(gram->non_terminals);
    if (S_f == '\0') {
        return ERROR_NO_FREE_NON_TERMINAL;
    }

    /* ---- Initialisation de la grammaire temporaire ---- */
    Grammar tmp_gram = {0};

    /* -- Inistitalisation terminaux et non terminaux -- */

        /* Non-terminaux */
        tmp_gram.non_terminals = malloc(strlen(gram->non_terminals) + 2);
        if (tmp_gram.non_terminals == NULL) {
            free_grammar(&tmp_gram);
            return ERROR_OUT_OF_MEMORY;
        }
        strcpy(tmp_gram.non_terminals, gram->non_terminals); 
        tmp_gram.non_terminals[strlen(gram->non_terminals)] = S_f;                     
        tmp_gram.non_terminals[strlen(gram->non_terminals) + 1] = '\0';
    

        /* Terminaux */
        tmp_gram.terminals = malloc(strlen(gram->terminals) + 1);
        if (tmp_gram.terminals == NULL) {
            free_grammar(&tmp_gram);
            return ERROR_OUT_OF_MEMORY;
        }
        strcpy(tmp_gram.terminals, gram->terminals);

        /* Axiome */
        tmp_gram.start = 'S';


    /* --- Parcours de tout la grammaire ligne par ligne --- */
    for ( size_t i = 0; i < gram->rules_size; i++ ) {


        /* --- Cas : A -> Bw  <=> B' -> wA' --- */
        if (strchr(NON_TERMINALS, gram->rules[i].right[0]) != NULL) {

            /* Construction de left */
            left = malloc(2);
            if (left == NULL) {
                free_grammar(&tmp_gram);
                return ERROR_OUT_OF_MEMORY;
            }
            /* -- Cas : A -> Sw -- */
            if (gram->rules[i].right[0] == 'S') left[0] = S_f;
            else left[0] = gram->rules[i].right[0];
            
            left[1] = '\0';
 
            /* Construction de right */
            right = malloc(strlen(gram->rules[i].right) + 1);
            if (right == NULL) {
                free_grammar(&tmp_gram);
                free(left);
                return ERROR_OUT_OF_MEMORY;
            }
            strcpy(right, gram->rules[i].right + 1);

            /* -- Cas : S -> Bw -- */
            if (gram->rules[i].left[0] == 'S') right[strlen(gram->rules[i].right) - 1] = S_f;
            else right[strlen(gram->rules[i].right) - 1] = gram->rules[i].left[0];

            right[strlen(gram->rules[i].right)] = '\0';
        }

        /* --- Cas : A -> w  <=> S' -> wA' --- */
        else {

            /* Construction de left */
            left = malloc(2);
            if (left == NULL) {
                free_grammar(&tmp_gram);
                return ERROR_OUT_OF_MEMORY;
            }
            left[0] = 'S';
            left[1] = '\0';


            /* Construction de right */
            right = malloc(strlen(gram->rules[i].right) + 2);
            if (right == NULL) {
                free_grammar(&tmp_gram);
                free(left);
                return ERROR_OUT_OF_MEMORY;
            }
            /* -- Cas : A -> E <=> S' -> A' -- */
            if (strcmp("E",gram->rules[i].right) == 0) {
                /* -- Cas : S -> E <=> S' -> S_f -- */
                if (gram->rules[i].left[0] == 'S') right[0] = S_f;
                else right[0] = gram->rules[i].left[0];

                right[1] = '\0';
            }
            else {
                strcpy(right, gram->rules[i].right);

                /* -- Cas : S -> w <=> S' -> wS_f -- */
                if (gram->rules[i].left[0] == 'S') right[strlen(gram->rules[i].right)] = S_f;
                else right[strlen(gram->rules[i].right)] = gram->rules[i].left[0];

                right[strlen(gram->rules[i].right) + 1] = '\0';
            }
        }

        /* --- Verification que la regle n'existe pas deja --- */
        if (rule_exists(&tmp_gram, left, right) == 0) {
            if (add_rule(&tmp_gram, left, right) != ERROR_NONE) {
                free_grammar(&tmp_gram);
                free(left);
                free(right);
                return ERROR_OUT_OF_MEMORY;
            }
        }
        else {
            free(left);
            free(right);
        }
    }

    /* --- Ajoute de S_f -> E --- */

    /* Construction de left */
    left = malloc(2);
    if (left == NULL) {
        free_grammar(&tmp_gram);
       return ERROR_OUT_OF_MEMORY;
    }
    left[0] = S_f;
    left[1] = '\0';
    

    /* Construction de right */
    right = malloc(2);
    if (right == NULL) {
        free_grammar(&tmp_gram);
        free(left);
        return ERROR_OUT_OF_MEMORY;
    }
    right[0] = 'E';
    right[1] = '\0';

    /* --- Verification que la regle n'existe pas deja --- */
    if (rule_exists(&tmp_gram, left, right) == 0) {
        if (add_rule(&tmp_gram, left, right) != ERROR_NONE) {
            free_grammar(&tmp_gram);
            free(left);
            free(right);
            return ERROR_OUT_OF_MEMORY;
        }
    }
    else {
        free(left);
        free(right);
    }


    /* --- Transfere tmp_gram -> gram --- */
    free_grammar(gram);
    *gram = tmp_gram;

    return ERROR_NONE;
}

ErrorCode split_terminals( Grammar *gram ) {
    /* Variable de teste */
    ErrorCode result;

    /* Initialisation de la grammaire temporaire */
    Grammar tmp_gram = {0};

    /* -- Inistitalisation terminaux et non terminaux -- */

        /* Non-terminaux */
        tmp_gram.non_terminals = strdup(gram->non_terminals);
        if (tmp_gram.non_terminals == NULL) {
            return ERROR_OUT_OF_MEMORY;
        }

        /* Terminaux */
        if (gram->terminals != NULL) {
            tmp_gram.terminals = strdup(gram->terminals);
            if (tmp_gram.terminals == NULL) {
                free_grammar(&tmp_gram);
                return ERROR_OUT_OF_MEMORY;
            }
        }

        /* Axiome */
        tmp_gram.start = 'S';

    /* --- Parcours de tout la grammaire ligne par ligne --- */
    for ( size_t i = 0; i < gram->rules_size; i++ ) {

        /* --- Cas : X -> aY --- */
        if (strspn(gram->rules[i].right, TERMINALS) <= 1) {
            /* -- Copie de la grammaire d'origine -- */
            char *membre_droit = strdup(gram->rules[i].right);
            if (membre_droit == NULL) {
                free_grammar(&tmp_gram);
                return ERROR_OUT_OF_MEMORY;
            }
            char *membre_gauche = strdup(gram->rules[i].left);
            if (membre_gauche == NULL) {
                free(membre_droit);
                free_grammar(&tmp_gram);
                return ERROR_OUT_OF_MEMORY;
            }

            /* -- Ajoute de la nouvelle regle -- */
            result = add_rule(&tmp_gram, membre_gauche, membre_droit);
            if (result != ERROR_NONE) {
                free(membre_droit);
                free(membre_gauche);
                free_grammar(&tmp_gram);
                return result;
            }
        }

        /* --- Cas : X -> abY OU X -> ab <=> X -> aZ | Z -> bY  OU Z -> b --- */
        size_t taille_chaine;

        if ((taille_chaine = strspn(gram->rules[i].right, TERMINALS)) > 1) {

            char *membre_gauche = strdup(gram->rules[i].left);
            if (membre_gauche == NULL) {
                free_grammar(&tmp_gram);
                return ERROR_OUT_OF_MEMORY;
            }
            char *membre_droit;
            char new_nterm;
            char *tmp_nterm;

            for ( size_t j = 0; j < taille_chaine; j++) {

                /* --- Construction membre droit --- */
                char *right = malloc(3);
                if (right == NULL) {
                    free(membre_gauche);
                    free_grammar(&tmp_gram);
                    return ERROR_OUT_OF_MEMORY;
                }

                /* -- Cas : milieu de la chaine -- */
                if (j != taille_chaine - 1) {
                    /* - Rechceche du nouveau non-terminal - */
                    new_nterm = find_non_terminal(tmp_gram.non_terminals);
                    if (new_nterm == '\0') {
                        free(right);
                        free(membre_gauche);
                        free_grammar(&tmp_gram);
                        return ERROR_NO_FREE_NON_TERMINAL;
                    }

                    right[0] = gram->rules[i].right[j];
                    right[1] = new_nterm;
                    right[2] = '\0';
                }
                /* -- Cas : fin de la chaine -- */
                else {
                    right[0] = gram->rules[i].right[j];
                    right[1] = gram->rules[i].right[j+1];
                    right[2] = '\0';
                }

                /* -- Ajout au membre droite -- */
                membre_droit = right;

                /* --- Ajoute de la regle a la tmp_gram --- */
                result = add_rule(&tmp_gram, membre_gauche, membre_droit);
                if (result != ERROR_NONE) {
                    free(membre_gauche);
                    free(membre_droit);
                    free_grammar(&tmp_gram);
                    return result;
                }

                /* -- Cas : milieu de la chaine -> ajout du nouveau non-terminal et passage au membre gauche suivant -- */
                if (j != taille_chaine - 1) {

                    /* --- Ajoute du nouveau non-terminal dans la liste de tmp_gram --- */
                    tmp_nterm = malloc(strlen(tmp_gram.non_terminals) + 2);

                    if (tmp_nterm == NULL) {
                        free_grammar(&tmp_gram);
                        return ERROR_OUT_OF_MEMORY;
                    }

                    strcpy(tmp_nterm, tmp_gram.non_terminals);
                    tmp_nterm[strlen(tmp_gram.non_terminals)] = new_nterm;
                    tmp_nterm[strlen(tmp_gram.non_terminals) + 1] = '\0';

                    free(tmp_gram.non_terminals);
                    tmp_gram.non_terminals = tmp_nterm;

                    /* --- Construction membre gauche --- */
                    char *left = malloc(2);
                    if (left == NULL) {
                        free_grammar(&tmp_gram);
                        return ERROR_OUT_OF_MEMORY;
                    }
                    left[0] = new_nterm;
                    left[1] = '\0';

                    membre_gauche = left;
                }
            }
        }
    }

    free_grammar(gram);
    *gram = tmp_gram;

    #ifdef DEBUG
        printf( "split terminals from grammar:\n" );
        print_grammar( gram );
    #endif

    return ERROR_NONE;
}


ErrorCode remove_invalide_S_case( Grammar *gram ) {
    /* Variable de teste */
    ErrorCode result;
    bool right_E = false;
    bool right_S = false;

    /* Initialisation de la grammaire temporaire */
    Grammar tmp_gram = {0};

    /* -- Inistitalisation terminaux et non terminaux -- */

        /* Non-terminaux */
        tmp_gram.non_terminals = strdup(gram->non_terminals);
        if (tmp_gram.non_terminals == NULL) {
            return ERROR_OUT_OF_MEMORY;
        }

        /* Terminaux */
        if (gram->terminals != NULL) {
            tmp_gram.terminals = strdup(gram->terminals);
            if (tmp_gram.terminals == NULL) {
                free_grammar(&tmp_gram);
                return ERROR_OUT_OF_MEMORY;
            }
        }

        /* Axiome */
        tmp_gram.start = 'S';
    
    /* --- Recherche si il est naissaisaire de modifier tout la grammaire --- */
    for ( size_t i = 0; i < gram->rules_size; i++ ) {
        if (gram->rules[i].left[0] == 'S' && gram->rules[i].right[0] == 'E') {
            right_E = true;
        }
        else if (gram->rules[i].right[strlen(gram->rules[i].right) - 1] == 'S') {
            right_S = true;
        }
    }

    /* --- Resultat de la recherche est reponse en fonction de modif --- */

    /* -- Cas : right_E = true ET right_S = true -- */
    if (right_E == true && right_S == true) {

        /* -- Recherche du nouveau non-terminal a ajouter -- */
        char new_nterm = find_non_terminal(gram->non_terminals);
        if ( new_nterm == '\0' ) {
            free_grammar(&tmp_gram);
            return ERROR_NO_FREE_NON_TERMINAL;
        }

        /* -- Ajoute du nouveau non-terminal a la tmp_gram -- */
        char *tmp_nterm = malloc(strlen(tmp_gram.non_terminals) + 2);

        if (tmp_nterm == NULL) {
            free_grammar(&tmp_gram);
            return ERROR_OUT_OF_MEMORY;
        }

        strcpy(tmp_nterm, tmp_gram.non_terminals);
        tmp_nterm[strlen(tmp_gram.non_terminals)] = new_nterm;
        tmp_nterm[strlen(tmp_gram.non_terminals) + 1] = '\0';

        free(tmp_gram.non_terminals);
        tmp_gram.non_terminals = tmp_nterm;

        /* -- Parcours des regle ligne par ligne -- */
        for (size_t i = 0; i < gram->rules_size; i++) {

            /* -- Cas : General non modifier (pas de S dans le membre droit) -- */
            if (gram->rules[i].right[strlen(gram->rules[i].right) - 1] != 'S') {

                /* -- Copie de la grammaire d'origine -- */
                char *membre_droit = strdup(gram->rules[i].right);
                if (membre_droit == NULL) {
                    free_grammar(&tmp_gram);
                    return ERROR_OUT_OF_MEMORY;
                }
                char *membre_gauche = strdup(gram->rules[i].left);
                if (membre_gauche == NULL) {
                    free(membre_droit);
                    free_grammar(&tmp_gram);
                    return ERROR_OUT_OF_MEMORY;
                }

                /* -- Ajoute de la regle d'origine -- */
                result = add_rule(&tmp_gram, membre_gauche, membre_droit);
                if (result != ERROR_NONE) {
                    free(membre_droit);
                    free(membre_gauche);
                    free_grammar(&tmp_gram);
                    return result;
                }

                /* -- Cas : S -> a <=> S -> a | new_nterm -> a (et refus de S -> E <=> X -> E) -- */
                if (gram->rules[i].left[0] == 'S' && gram->rules[i].right[0] != 'E') {
                    /* -- Copie du membre droit de la grammaire d'origine et construction du nouveau membre gauche -- */
                    char *membre_droit = strdup(gram->rules[i].right);
                    if (membre_droit == NULL) {
                        free_grammar(&tmp_gram);
                        return ERROR_OUT_OF_MEMORY;
                    }
                    char *membre_gauche = malloc(2);
                    if (membre_gauche == NULL) {
                        free(membre_droit);
                        free_grammar(&tmp_gram);
                        return ERROR_OUT_OF_MEMORY;
                    }
                    membre_gauche[0] = new_nterm;
                    membre_gauche[1] = '\0';

                    /* -- Ajoute de la nouvelle regle -- */
                    result = add_rule(&tmp_gram, membre_gauche, membre_droit);
                    if (result != ERROR_NONE) {
                        free(membre_droit);
                        free(membre_gauche);
                        free_grammar(&tmp_gram);
                        return result;
                    }
                }
            }
            /* -- Cas : 'S' dans le membre droit -- */
            else {
                /* -- Copie du membre gauche de la grammaire d'origine et construction du nouveau membre droite -- */
                char *membre_gauche = strdup(gram->rules[i].left);
                if (membre_gauche == NULL) {
                    free_grammar(&tmp_gram);
                    return ERROR_OUT_OF_MEMORY;
                }
                char *membre_droit = malloc(strlen(gram->rules[i].right) + 1);
                if (membre_droit == NULL) {
                    free(membre_gauche);
                    free_grammar(&tmp_gram);
                    return ERROR_OUT_OF_MEMORY;
                }
                strcpy(membre_droit, gram->rules[i].right);
                membre_droit[strlen(gram->rules[i].right) - 1] = new_nterm;

                /* -- Ajoute de la nouvelle regle -- */
                result = add_rule(&tmp_gram, membre_gauche, membre_droit);
                if (result != ERROR_NONE) {
                    free(membre_droit);
                    free(membre_gauche);
                    free_grammar(&tmp_gram);
                    return result;
                }

                /* -- Cas : S -> aS <=> S -> aX | {X -> aX} -- */
                if (gram->rules[i].left[0] == 'S' && gram->rules[i].right[0] != 'E') {

                    /* -- Construction des nouveaux membres -- */
                    char *membre_gauche = malloc(2);
                    if (membre_gauche == NULL) {
                        free_grammar(&tmp_gram);
                        return ERROR_OUT_OF_MEMORY;
                    }
                    membre_gauche[0] = new_nterm;
                    membre_gauche[1] = '\0';

                    char *membre_droit = malloc(strlen(gram->rules[i].right) + 1);
                    if (membre_droit == NULL) {
                        free(membre_gauche);
                        free_grammar(&tmp_gram);
                        return ERROR_OUT_OF_MEMORY;
                    }
                    strcpy(membre_droit, gram->rules[i].right);
                    membre_droit[strlen(gram->rules[i].right) - 1] = new_nterm;

                    /* -- Ajoute de la nouvelle regle -- */
                    result = add_rule(&tmp_gram, membre_gauche, membre_droit);
                    if (result != ERROR_NONE) {
                        free(membre_droit);
                        free(membre_gauche);
                        free_grammar(&tmp_gram);
                        return result;
                    }
                }
            }
        }

        /* --- transfer de la grammaire temporaire dans la grammaire d'origine --- */
        free_grammar(gram);
        *gram = tmp_gram;


        #ifdef DEBUG
            printf( "removed invalid S case from grammar:\n" );
            print_grammar( gram );
        #endif

        return ERROR_NONE;
    }
    /* -- Autre cas -- */
    else {
        free_grammar(&tmp_gram);
        return ERROR_NONE;
    }
}

ErrorCode to_right_recursive( Grammar *gram ) {
    /* - Initialisation de la nouvelle grammaire - */
    ErrorCode result;

    /* --- Teste de la linearité de la fonction --- */
    LinearCode test_linearity = get_linearity_type3(gram);

    /* --- Cas : LINEAR_NONE --- */
    if (test_linearity == LINEAR_NONE) return ERROR_NOT_LINEAR;

    /* --- Cas : LINEAR_LEFT --- */
    if(test_linearity == LINEAR_LEFT) {
        result = from_left_to_right_lineare(gram);
        if(result != ERROR_NONE) return result;
    }

    /* --- Simplification de la grammaire lineaire --- */

    /* -- Suppression des epsilon -- */
    result = remove_epsilon(gram);
    if (result != ERROR_NONE) return result;

    /* -- Suppresion des cas : X -> Y -- */
    result = remove_unit(gram);
    if (result != ERROR_NONE) return result;

    /* -- Suppression des regle inutile -- */
    result = remove_useless(gram);
    if(result != ERROR_NONE) return result;

    /* -- Suppression des cas : X -> abY -- */
    result = split_terminals(gram);
    if(result != ERROR_NONE) return result;

    /* -- Suppression des cas : S -> E | S -> aS -- */
    result = remove_invalide_S_case(gram);
    if(result != ERROR_NONE) return result;

    /* --- Teste final de la grammaire --- */
    result = is_right_recursive(gram);
    if(result != ERROR_NONE) return result;

    return ERROR_NONE;
}   