#ifndef RIGHT_RECURSIVE_H
#define RIGHT_RECURSIVE_H

#include "errors.h"
#include "grammar.h"
#include "chomsky.h"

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
 * @return le sens de linéarité de la grammaire, LINEAR_NONE si elle n'est pas de type 3, sinon :
 *          LINEAR_BOTH, LINEAR_RIGHT, LINEAR_LEFT
 */
LinearCode get_linearity_type3( Grammar *gram );

/**
 * @brief Transforme une grammaire linéaire gauche en grammaire linéaire droite équivalente.
 *
 * @param gram Pointeur vers la grammaire, remplacée par la nouvelle en cas de succès
 * @return ERROR_NONE en cas de succès, sinon ERROR_NO_FREE_NON_TERMINAL ou ERROR_OUT_OF_MEMORY
 */
ErrorCode from_left_to_right_lineare( Grammar *gram );

/**
 * @brief Transforme une grammaire linéaire droite ou gauche en grammaire récursive droite équivalente.
 *
 * @param gram Pointeur vers la grammaire, modifiée en cas de succès
 * @return ERROR_NONE en cas de succès, sinon un code d'erreur :
 *         grammaire non linéaire, plus de non-terminal disponible, ou ERROR_OUT_OF_MEMORY
 */
ErrorCode to_right_recursive( Grammar *gram );


ErrorCode split_terminals( Grammar *gram );


ErrorCode remove_invalide_S_case( Grammar *gram );

#endif