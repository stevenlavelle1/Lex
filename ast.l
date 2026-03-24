%{

typedef struct AST AST;

#include "ast.tab.h"
#include <string.h>
#include <stdlib.h>
%}

%%
[ \t\r\n]+               ;/* skip whitespace */

"int"                    { return INT; }
[A-Za-z_][A-Za-z0-9_]*   { yylval.id = strdup(yytext); return ID; }
[0-9]+                   { yylval.num = atoi(yytext); return NUM; }

"="                      { return '='; }
";"                      { return ';'; }
","                      { return ','; }
"("                      { return '('; }
")"                      { return ')'; }
"{"                      { return '{'; }
"}"                      { return '}'; }

"+"                      { return '+'; }
"-"                      { return '-'; }
"*"                      { return '*'; }
"/"                      { return '/'; }

.                        { /* ignore any other character */ }
%%
int yywrap(void) {
    return 1;
}
