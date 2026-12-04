#include "parser_text.h"

void strcpy_no_blanks( char *dest, const char *src ) {
    int i = 0;
    int j = 0;

    while ( src[i] ) {
        if ( src[i] != ' ' && src[i] != '\t' )
            dest[j++] = src[i];
        i++;
    }
    
    dest[j] = '\0';
}