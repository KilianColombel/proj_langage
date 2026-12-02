#ifndef PARSER_H
#define PARSER_H

#include "errors.h"
#include "grammars/grammar.h"

typedef struct {
    char **items;
    size_t count;
} Sentence;

ErrorCode load_grammar( const char *path , Grammar *out );
ErrorCode load_words( const char *path , Sentence *out );

void free_grammar( Grammar *gram );
void free_words( Sentence *words );

#endif
