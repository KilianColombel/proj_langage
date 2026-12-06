#include "chomsky.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

ErrorCode remove_epsilon( Grammar *gram ) {
    if ( !gram || !gram->rules ) {
        return ERROR_NULL_POINTER;
    }

    ErrorCode result = ERROR_NONE;


    // --- repérage des non terminaux nullables ---

    int nullables[26] = {0};
    int changed;
    do {
        changed = 0;
        for ( size_t i = 0; i < gram->rules_size; i++ ) {
            int left_index = gram->rules[i].left[0] - 'A';

            // --- règle X -> A, avec X déjà nullable ---
            if ( nullables[ left_index ] ) {
                continue;
            }
            
            // --- règle X -> E ---
            if ( gram->rules[i].right[0] == EPSILON &&
                 gram->rules[i].right[1] == '\0' ) {
                nullables[ left_index ] = 1;
                changed = 1;
                continue;
            }

            // --- règle X -> Y_1Y_2...Y_k, Y_i nullables ---
            int nullable = 1;
            for ( char *iter = gram->rules[i].right; *iter != '\0'; iter++ ) {
                if ( *iter < 'A' || *iter > 'Z' || !nullables[ *iter - 'A' ] ) {
                    nullable = 0;
                    break;
                }
            } if ( nullable ) {
                nullables[ left_index ] = 1;
                changed = 1;
            }
        }
    } while(changed);


    // --- suppression des règles X -> E ---
    size_t i = 0;
    while ( i < gram->rules_size ) {

        // --- règle X -> E ---
        if ( gram->rules[i].right[0] == EPSILON
          && gram->rules[i].right[1] == '\0'
          && gram->rules[i].left[0]  != gram->start ) {
            result = rm_rule( gram, &gram->rules[i] );
            if ( result != ERROR_NONE ) return result;
        } else {
            i++;
        }
    }


    // --- ajout des nouvelles règles --- 

    size_t last_index = 0;
    size_t rules_size;
    do {
        changed = 0;
        rules_size = gram->rules_size;
        for ( size_t i = last_index; i < rules_size; i++ ) {
            char *left =  gram->rules[i].left;
            char *right = gram->rules[i].right;

            size_t right_size = strlen( right );
            
            // --- X -> a, a composé de non terminaux ---
            for ( size_t j = 0; j < right_size; j++ ) {

                // --- S -> E ---
                if ( right_size == 1 && left[0] != gram->start ) continue;

                // --- pas un terminal ou pas un non terminal nullable ---
                char curr_symbol = right[j];
                if ( curr_symbol < 'A' || curr_symbol > 'Z' || !nullables[ curr_symbol - 'A' ] ) continue;
                

                // --- on sait maintenant que "j" décrit un non terminal nullable ---

                // --- nouvelle règle qu'on va construire et ajouter ---
                char *new_left =  strdup( left );
                if ( !new_left ) return ERROR_OUT_OF_MEMORY;
                
                char *new_right = malloc( right_size == 1 ? 2 : right_size );
                if ( !new_right ) return ERROR_OUT_OF_MEMORY;

                if ( right_size == 1 ) {                                        // X -> E
                    snprintf( new_right, 2, "%c", EPSILON);
                } else {                                                        // X -> aYb, Y nullable
                    strncpy( new_right,     right        ,  j );                // copie de a dans new_right
                    strncpy( new_right + j, right + j + 1,  right_size - j);    // copie de b à la suite
                }

                // --- on va ajouter X -> ab, si elle n'existe pas déjà! ---
                if ( rule_exists( gram, left, new_right ) ) {
                    free( new_right );
                    free( new_left );
                    continue;
                }

                // --- on ajoute enfin X -> ab ---
                result = add_rule( gram, new_left, new_right );
                if ( result != ERROR_NONE ) {
                    free( new_left );
                    free( new_right );
                    return result;
                }
                changed = 1;
            }
        }
        last_index = rules_size;
    } while(changed);
    
#ifdef DEBUG
    printf( "removed epsilon from grammar:\n" );
    print_grammar( gram );
#endif

    return result;
}

ErrorCode remove_unit( Grammar *gram ) { // TODO algorithme de floyd warshall ???
    if ( !gram ) return ERROR_NULL_POINTER;

    ErrorCode result = ERROR_NONE;

    size_t rules_size = gram->rules_size;
    for ( size_t i = 0; i < rules_size; i++ ) {
        if ( !is_unit_rule( &gram->rules[i] ) ) continue;       // on ignore les règles non unitaires
        
        char *left =  gram->rules[i].left;
        char *right = gram->rules[i].right;

        int unit[26] = {0};

        // --- on marque la règle unitaire ---
        unit[ right[0] - 'A' ] = 1;

        // --- on marque ensuite tous les non terminaux atteignables à partir de là ---
        int found;
        do {
            found = 0;
        for ( size_t j = 0; j < rules_size; j++ ) {
            Rule *rule = &gram->rules[j];
            char tmp_left =  rule->left[0];
            char tmp_right = rule->right[0];

            if ( !unit[ tmp_left - 'A' ] || !is_unit_rule( rule ) ) continue;    // pas une règle unitaire, on passe
            
            int target = tmp_right - 'A';
            if ( !unit[target] ) {
                unit[target] = 1;
                found = 1;
            }
        }
        } while ( found );

        // --- on recopie les règles non unitaires des symboles marqués ---
        for ( size_t j = 0; j < rules_size; j++ ) {
            Rule *rule = &gram->rules[j];

            if ( !unit[ rule->left[0] - 'A' ] ) continue;   // on passe les règles qui n'amènent pas sur une règle unitaire 
            if ( is_unit_rule(rule) ) continue;             // on recopie pas une règle unitaire
            if ( rule->right[0] == EPSILON && rule->right[1] == '\0' && left[0] != gram->start ) continue;

            if ( rule_exists( gram, left, rule->right ) ) continue;

            char *new_left  = strdup( left );
            char *new_right = strdup( rule->right );
            if ( !new_left || !new_right ) {
                free( new_left );
                free( new_right );
                return ERROR_OUT_OF_MEMORY;
            }

            result = add_rule( gram, new_left, new_right );
            if ( result != ERROR_NONE ) {
                free( new_left );
                free( new_right );
                return result;
            }
        }
    }

    // --- on supprime les règles unitaires ---
    size_t i = 0;
    while ( i < gram->rules_size ) {
        Rule *rule = &gram->rules[i];

        if ( is_unit_rule( rule ) ) {
            result = rm_rule( gram, rule );
            if ( result != ERROR_NONE ) return result;
        } 
        else i++;
    }

#ifdef DEBUG
    printf( "removed unit rules from grammar:\n" );
    print_grammar( gram );
#endif

    return result;
}