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

    for ( size_t i = 0; i < gram->rules_size; i++) {

        // --- règle X -> E ---
        if ( gram->rules[i].right[0] == EPSILON
          && gram->rules[i].left[0]  != gram->start ) {
            result = rm_rule( gram, &gram->rules[i] );
            if ( result != ERROR_NONE ) return result;
        }
    }


    // --- ajout des nouvelles règles --- 

    size_t last_index = 0;
    size_t rules_size;
    do {
        changed = 0;
        rules_size = gram->rules_size;
        for ( size_t i = last_index; i < rules_size; i++ ) {

            size_t right_size = strlen( gram->rules[i].right );
            
            // --- S -> E ---
            if ( right_size == 1 && gram->rules[i].right[0] == EPSILON ) continue;

            // --- X -> a, a composé de non terminaux ---
            for ( size_t j = 0; j < right_size; j++ ) {
                
                // --- S -> E ---
                if ( right_size == 1 && gram->rules[i].left[0] != gram->start ) continue;

                // --- pas un terminal ou pas un non terminal nullable ---
                char curr_symbol = gram->rules[i].right[j];
                if ( curr_symbol < 'A' || curr_symbol > 'Z' || !nullables[ curr_symbol - 'A' ] ) continue;
                

                // --- on sait maintenant que j décrit un non terminal nullable ---

                // --- nouvelle règle qu'on va construire et ajouter ---
                char *tmp_right = malloc( right_size * sizeof(char) );
                if ( !tmp_right ) return ERROR_OUT_OF_MEMORY;

                if ( right_size == 1 ) {            // supposons X -> Y, Y nullable
                    tmp_right[0] = EPSILON;         // X -> E
                    tmp_right[1] = '\0';
                } else {                                                    // supposons X -> aYb, Y nullable
                    memcpy( tmp_right, gram->rules[i].right, j );           // tmp_right = a
                    strcpy( tmp_right + j, gram->rules[i].right + j + 1 );  // tmp_right = ab
                }

                // --- on va ajouter X -> ab, si elle n'existe pas déjà ---
                if ( rule_exists( gram, gram->rules[i].left, tmp_right ) ) {
                    free( tmp_right );
                    continue;
                }

                // --- on copie le symbole de gauche ---
                char *tmp_left = malloc( strlen( gram->rules[i].left ) + 1 );
                if ( !tmp_left ) {
                    free( tmp_right );
                    return ERROR_OUT_OF_MEMORY;
                }
                strcpy( tmp_left, gram->rules[i].left );

                // --- on ajoute enfin X -> ab ---
                result = add_rule( gram, tmp_left, tmp_right );
                if ( result != ERROR_NONE ) {
                    free( tmp_left );
                    free( tmp_right );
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
