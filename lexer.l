%{
#include <stdio.h>
%}

/*keywords*/
KEYWORD        void|int|float|char|double|return|if|else|for|while|long|short|switch|case|break
ID             [a-zA-Z_][a-zA-Z0-9_]*
FLOAT_CONST    [0-9]+\.[0-9]+
INT_CONST      [0-9]+
ARITH_OP       [+\-*/=]
SPECIAL        [,;(){}\[\]]
NEWLINE        \n

%%
// Print when given pattern is matched
{KEYWORD}        { printf("%s Reserved Keyword\n", yytext); }
{ID}             { printf("%s Identifier\n", yytext); } /*match integers*/
{FLOAT_CONST}    { printf("%s Floating Number\n", yytext); }
{INT_CONST}      { printf("%s Constant\n", yytext); }
{ARITH_OP}       { printf("%s Arithmetic Operator\n", yytext); }
{SPECIAL}        { printf("%s Special Operator\n", yytext); }

\/\/.*                    { printf("1 Comments Ignored\n"); }   // Single-line comments

[ \t\r]+          ;/*ignore spaces and newlines*/
{NEWLINE}         ;  
.                 { printf("%s Unknown\n", yytext); }

%%

int main() {
    yylex();
    return 0;
}
