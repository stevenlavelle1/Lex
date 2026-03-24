%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// handles error and lexer function
void yyerror(const char *);
int yylex(void);
extern FILE* yyin;
extern void yyrestart(FILE* input_file);
int reset_needed = 0;
%}

%token IDENTIFIER ERROR

%%
// If the lexer returns an id
program:
    IDENTIFIER          { printf("Valid Identifier\n"); YYACCEPT; }
    ;
%%

void yyerror(const char *s) {
    printf("Error. Failed to parse\n");
}

void reset_lexer() {
    yyrestart(yyin);
    reset_needed = 0;
}

int main(void) {
    char input[100];
    
    while(1) {
        printf("Enter identifier: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Remove newlines
        input[strcspn(input, "\n")] = '\0';
        
        // Create input file
        yyin = fmemopen(input, strlen(input), "r");
        
        // Parse the inpu
        if (yyparse() != 0 || reset_needed) {
            // Error occurred, reset lexer for next input
            reset_lexer();
        }
        fclose(yyin);
    }
    
    return 0;
}