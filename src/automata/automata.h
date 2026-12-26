#ifndef AUTOMATA_H
#define AUTOMATA_H

#include "errors.h"
#include "grammars/grammar.h"

#define FINAL_STATE '#'     /**< état final q_f, ajouté à la construction */


/** @brief Structure de donnée representant les transition */
typedef struct {
    char start;     /**< etat de depart */
    char value;     /**< valeur de la transition */
    char end;       /**< etat d'arrivée */
} Transition;

/** @brief Strucutre de donnée representant l'automate */
typedef struct {
    char *etat;                 /**< ensemle des etat de l'automate */
    char *sigma;                /**< alphabet utiliser */
    char etat_init;             /**< etat initial */
    char *etat_finaux;          /**< ensemble des etat finaux */
    Transition *transition;     /**< ensemble des transition de l'automate */
    size_t transition_size;     /**< nombre de transition de l'automate */
} Automata;


/**
 * @brief Transforme une grammaire en un automate associée
 * @param gram Represente la  grammaire a transformer
 * @return ERROR_NONE si l'automate est valide, sinon ERROR_AUTOMATA
 */
ErrorCode grammar_into_automata(Grammar *gram, Automata *automata);

/**
 * @brief Libere la memoire de tout les elements d'un automate
 * @param automata Represente l'automate a liberer
 */
void free_automata(Automata *automata);

/**
 * @brief Ajoute d'une transition a un automate donnée
 * @param automata Represente dans quelle automate ajouter la transition
 * @param start Etat de debut de la transition
 * @param value Valeur de la transition
 * @param end Etat de fin de la transition
 * @return ERROR_NONE si l'automate est valide, sinon ERROR_OUT_OF_MEMORY
 */
ErrorCode add_transition(Automata *automata, char start, char value, char end);

/**
 * @brief crée un fichier dot avec l'affichage de l'automate
 * @param automata Represente l'automate a afficher
 * @return ERROR_NONE lorsque sa fonction
 */
ErrorCode automata_to_dot(Automata *automata);

/**
 * @brief Permet de voir si le mots passer en entrée est reconnu par l'automate
 * @param automata Represente l'automate utiliser
 * @param word Represente le mot a tester
 * @return ERROR_NONE lorsque sa fonction
 */
ErrorCode word_recognizer(Automata *automata, const char *word);

#endif