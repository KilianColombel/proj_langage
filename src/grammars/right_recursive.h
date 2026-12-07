#ifndef RIGHT_RECURSIVE_H
#define RIGHT_RECURSIVE_H

#include "errors.h"
#include "grammar.h"

/** @enum Code qui permet d'obtenir la linearité d'une grammaire */
typedef enum {
    LINEAR_RIGHT,
    LINEAR_LEFT,
    LINEAR_BOTH,
    LINEAR_NONE,
} LinearCode;

/**
 * @brief Regarde si la grammaire est conformer au regles enoncé dans le sujet (recursive droite)
 * 
 * @param gram Pointeur vers la grammaire
 * @return ERROR_NONE en cas de succès et un code d'erreur, sinon ERROR_GRAMMAR_RR
 */
ErrorCode is_right_recursive( Grammar *gram );

/**
 * @brief Renvoie la linearité de la grammaire donner en entrée
 * 
 * @param gram Pointeur vers la grammaire
 * @return le sens de linéarité de la grammaire, LINEAR_NONE si elle n'est pas de type 3
 */
LinearCode get_linearity_type3( Grammar *gram );

/**
 * @brief Renvoie la linearité de la grammaire donner en entrée
 * 
 * @param gram Pointeur vers la grammaire
 * @return le sens de linéarité de la grammaire, LINEAR_NONE si elle n'est pas de type 3
 */

#endif