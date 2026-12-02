#ifndef WORDS_PARSER_H
#define WORDS_PARSER_H

#include <stddef.h>
#include "words/words.h"

/**
 * @brief Charge les mots d'un fichier texte
 *
 * @param path Chemin du fichier à lire
 * @param out Struct Words à remplir
 * @return ERROR_NONE en cas de succès ou un code d'erreur
 */
ErrorCode load_words( const char *path , Words *out );

/**
 * @brief Ajoute un mot à la liste
 * 
 * @param words Liste de mots initialisée
 * @param n_word Pointeur vers le mot à ajouter
 * @return ERROR_NONE en cas de succès ou code d'erreur
 */
ErrorCode add_word( Words *words, char *n_word );

/**
 * 
 */
void free_words( Words *words );

#endif
