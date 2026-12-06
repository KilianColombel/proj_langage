#ifndef CHOMSKY_H
#define CHOMSKY_H

#include "errors.h"
#include "grammar.h"

/**
 * @brief Tente de transformer une grammaire en forme normale de Chomsky
 * @param gram La grammaire algébrique correcte à transformer
 * @return ERROR_NONE en cas de succès, ou un code d'erreur
 */
ErrorCode to_cnf( Grammar *gram );

/**
 * @brief Supprime les règles vers le mot vide d'une grammaire algébrique
 * @param gram La grammaire algébrique correcte à transformer
 * @return ERROR_NONE en cas de succès, ou un code d'erreur
 */
ErrorCode remove_epsilon( Grammar *gram );

ErrorCode remove_unit( Grammar *gram );

#endif
