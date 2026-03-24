%{
#include <stdio.h>
#include <stdlib.h>
#include "arith_parser.tab.h"
void yyerror(char *);
extern int reset_needed;
%}

%%
[0-9]+      { yylval = atoi(yytext); return NUMBER; }
[-+*/()]    { return *yytext; }
[ \t\n]     ;
.           { reset_needed = 1; return ERROR; }
%%

int yywrap(void) {
    return 1;
}