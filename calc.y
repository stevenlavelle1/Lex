%{
#include <stdio.h>
#include <stdlib.h>

// Declare the lexer function
int yylex(void);
void yyerror(const char *s) {
    printf("Error. Failed to parse.\n");
    exit(1);
}
%}

%token NUM

// Define operator precedence and associativity
%left '+' '-'
%left '*' '/'

%%

input
    : expr '\n'     { printf("Result: %d\n", $1); exit(0); }
    | error '\n'    { yyerror("syntax error"); }
    ;

// rules
expr
    : expr '+' expr   { $$ = $1 + $3; }
    | expr '-' expr   { $$ = $1 - $3; }
    | expr '*' expr   { $$ = $1 * $3; }
    | expr '/' expr   { $$ = $1 / $3; }
    | '(' expr ')'    { $$ = $2;      }
    | NUM             { $$ = $1;      }
    ;

%%

int main(void) {
    printf("Enter arithmetic expression: ");
    yyparse();
    return 0;
}
