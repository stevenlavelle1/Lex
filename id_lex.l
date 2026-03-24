%{
#include <stdio.h>
#include "id_parser.tab.h"
extern int reset_needed;
%}

%%
[a-zA-Z][a-zA-Z0-9]*    { return IDENTIFIER; }
[ \t\n]                 ; 
.                       { reset_needed = 1; return ERROR; }
%%

int yywrap(void) {
    return 1;
}