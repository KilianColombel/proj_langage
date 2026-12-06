#ifndef GRAMMAR_PARSER_H
#define GRAMMAR_PARSER_H

#include "errors.h"
#include "grammars/grammar.h"

/**
 * @brief Charge les règles d'une grammaire depuis un fichier texte conformes au sujet :
 *
 * - Il y a une règle de production par ligne, sous la forme X -> aBcdefG avec un seul non-terminal à gauche.
 * - Les majuscules sauf E représentent les non-terminaux
 * - les minuscules, les terminaux
 * - E, le mot vide
 * - S, l'axiome
 * - D'éventuels espaces ou tabulations ignorées
 *
 * @param path Chemin du fichier à lire
 * @param out Grammaire à remplir
 * @return ERROR_NONE en cas de succès, ou un code d'erreur
 */
ErrorCode load_grammar( const char *path , Grammar *out );

#endif
