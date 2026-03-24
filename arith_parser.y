%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Flag used to reset the lexer when needed
int reset_needed = 0;

void yyerror(const char *s) {
    printf("Error. Failed to parse\n");
}

/* From the lexer */
int yylex(void);
extern FILE *yyin;
extern void yyrestart(FILE *input_file);
%}

/* Tokens from arith_lex.l */
%token NUMBER ERROR

/* Operator precedences*/
%left '+' '-'
%left '*' '/'

%%

/* Top‐level rule */
program
    : expr             { printf("Valid Arithmetic Expression\n"); YYACCEPT; }
    | expr ERROR       { yyerror("Unexpected character in input"); YYABORT; }
    ;

expr
    : expr '+' term
    | expr '-' term
    | term
    ;

term
    : term '*' factor
    | term '/' factor
    | factor
    ;

factor
    : NUMBER
    | '(' expr ')'
    ;
%%

int main(void) {
    char input[256];

    while (1) {
        printf("Enter arithmetic expression: ");
        if (!fgets(input, sizeof(input), stdin))
            break;

        /* Strip newline */
        input[strcspn(input, "\n")] = '\0';
       
        /* Feed the input string to the lexer */
        yyin = fmemopen(input, strlen(input), "r");
        yyrestart(yyin);
        reset_needed = 0;

        /* Parse it */
        yyparse();

        fclose(yyin);
    }
    return 0;
}
