#ifndef WORDS_H
#define WORDS_H

#include <stddef.h>
#include "errors.h"

/** 
 * @brief Ensemble de mots stockés dans un tableau de chaînes de caractères  
 */
typedef struct {
    char **items;           /**< Tableau des mots               */
    int *is_recognized;     /**< Le mot est reconnu ou non      */
    size_t words_size;      /**< Nombre de mots dans le tableau */
} Words;

/**
 * @brief Affiche les mots du tableau
 * @param words Mots à afficher
 */
void print_words( Words *words);

#endif
