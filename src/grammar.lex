%option noyywrap

%{
#include <stdio.h>
%}

word      [A-Za-z]+
blank     [ \t]+
arrow     "->"
or        "|"
new_line  \n

%%

{blank}     ;  /* On ignore les espaces et les tabulations. */
{new_line}  { printf("FIN DE LIGNE\n"); }
{word}      { printf("MOT : %s\n", yytext); }
{arrow}     { printf("FLECHE\n"); }
{or}        { printf("ALTERNATIVE\n"); }
.           { printf("CARACTERE INCONNU : %s\n", yytext); }

%%

int main(void)
{
    yylex();
    return 0;
}

/*
    flex -o grammar_lexer.c src/grammar.lex
    cc grammar_lexer -o lexer.exe
    cat gram | lexer.exe
*/