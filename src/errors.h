#ifndef PROJ_LANGAGE_ERRORS_H
#define PROJ_LANGAGE_ERRORS_H

/** @enum Codes de succès et d'erreur utilisés par le programme. */
typedef enum {
    ERROR_NONE = 0,
    ERROR_INPUT_SYNTAX,
    ERROR_FILE_IO,
    ERROR_OUT_OF_MEMORY,
    ERROR_LEXER_INIT,
    ERROR_NOT_TERMINAL,
    ERROR_NOT_NON_TERMINAL,
    ERROR_START,
    ERROR_GRAMMAR_RR,
    ERROR_NO_RULES,
    ERROR_NULL_POINTER,
    ERROR_NOT_TYPE_2,
    ERROR_RULE_NOT_FOUND,
    ERROR_LINEAR,
} ErrorCode;

#endif
