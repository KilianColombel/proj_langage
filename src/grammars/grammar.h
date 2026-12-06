#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <stddef.h>
#include "errors.h"

#define TERMINALS "abcdefghijklmnopqrstuvwxyz"
#define NON_TERMINALS "ABCDFGHIJKLMNOPQRSTUVWXYZ"
#define START_SYMBOL 'S'
#define EPSILON 'E'

/**
 * @file grammar.h
 * @brief Définitions et manipulation des grammaires
 */

/** 
 * @brief Règles de production composée de deux chaines de symboles
 */
typedef struct {
    char *left;     /**< chaine de symboles du membre gauche    */
    char *right;    /**< chaine de symboles du membre droit     */
} Rule;

/** 
 * @brief Grammaire, avec ses symboles, son axiome et ses règles
 */
typedef struct {
    char *terminals;        /**< la chaine des terminaux        */
    char *non_terminals;    /**< la chaine des non terminaux    */
    char start;             /**< le symbole de départ           */

    Rule *rules;            /**< tableau des règles Rule        */
    size_t rules_size;      /**< nombre de règles               */
} Grammar;

/**
 * @brief Vérifie les terminaux, les non-terminaux et l'axiome
 * @param gram La grammaire à vérifier
 * @return ERROR_NONE si les vérifications réussissent, sinon le premier code d'erreur
 */
ErrorCode validate_grammar( Grammar *gram );

/**
 * @brief Vérifie que chaque caractère de la chaine est un terminal autorisé
 * @param term La chaine de terminaux à vérifier
 * @return ERROR_NONE si la chaine est valide, sinon ERROR_NOT_TERMINAL
 */
ErrorCode validate_terminals(char *term);

/**
 * @brief Vérifie que chaque caractère de la chaine est un non-terminal autorisé
 * @param n_term La chaine de non-terminaux à vérifier
 * @return ERROR_NONE si la chaine est valide, sinon ERROR_NOT_NON_TERMINAL
 */
ErrorCode validate_non_terminals(char *n_term);

/**
 * @brief Vérifie que l'axiome correspond au symbole de départ attendu
 * @param start Le symbole de départ à vérifier
 * @return ERROR_NONE si l'axiome est valide, sinon ERROR_START
 */
ErrorCode validate_start_symbol(char start);

ErrorCode is_terminal( char c );
ErrorCode is_terminal_production( Rule *prod );

ErrorCode is_type_3( Grammar *gram );
ErrorCode is_type_2( Grammar *gram );
ErrorCode is_type_1( Grammar *gram );
// Regarde si la grammaire est conformer au regles enoncé dans le sujet (recursive droite)
ErrorCode is_right_recursive( Grammar *gram );

/**
 * @brief Ajoute une règle de production à une grammaire Grammar
 * 
 * @param gram Pointeur vers la grammaire
 * @param left Non terminal de gauche
 * @param right Non terminal de droite
 * @return ERROR_NONE en cas de succès et un code d'erreur sinon
 */
ErrorCode add_rule( Grammar *gram, char *left, char *right );

/**
 * @brief Retire une règle de production à une grammaire Grammar
 * 
 * @param gram Pointeur vers la grammaire
 * @param rule Pointeur vers une règle du tableau gram->rules
 * @note Les règles suivantes sont décalées : leurs adresses changent.
 * @return ERROR_NONE en cas de succès et un code d'erreur sinon
 */
ErrorCode rm_rule( Grammar *gram, Rule *rule );

/**
 * @brief Vérifie si une règle est présente dans une grammaire
 * 
 * 
 */
int rule_exists( Grammar *gram, char *left, char *right );

/**
 * 
 */
int is_unit_rule( Rule *rule );

/**
 * @brief Libère la mémoire allouée pour la grammaire
 * 
 * @param gram Pointeur vers la grammaire à libérer
 */
void free_grammar( Grammar *gram );

/**
 * @brief Affiche les règles et les symboles d'une grammaire
 * @param gram La grammaire à afficher
 */
void print_grammar( Grammar *gram );

#endif
