%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct AST {
    char *op;              
    char *val;             
    struct AST *left, *right;
} AST;

AST *make_leaf(char *v) {
    // Create a leaf node with a value num or id
    AST *n = malloc(sizeof(*n));
    n->op = NULL; n->val = v; n->left = n->right = NULL;
    return n;
}
AST *make_node(char *op, AST *l, AST *r) {
     // Create an internal node
    AST *n = malloc(sizeof(*n));
    n->op = op; n->val = NULL; n->left = l; n->right = r;
    return n;
}

static int _temp = 0, _pos = 0;
char *newtemp() {
    // creates temp
    char buf[16];
    sprintf(buf, "t%d", _temp++);
    return strdup(buf);
}

char *gen(AST *n) {
    // Recursively generate three-address
    if (!n->op) return n->val;

    char *l = gen(n->left);
    char *r = gen(n->right);

    if (strcmp(n->op, "=") == 0) {
        /* assignment: “pos = src dst” */
        printf("%d = %s %s\n", _pos++, r, l);
        return l;
    } else {
        /* arithmetic: “pos op arg1 arg2 temp” */
        char *t = newtemp();
        printf("%d %s %s %s %s\n", _pos++, n->op, l, r, t);
        return t;
    }
}

void yyerror(const char *s) {
    fprintf(stderr, "Parse error: %s\n", s);
    exit(1);
}
int yylex(void);
%}

%union {
    AST   *node;
    char  *id;
    int    num;
}

%token <id>  ID
%token <num> NUM
%token       INT

%type <node> expr term factor

%%

program
    : ID '(' ')' '{' decls stmts '}'
    ;

decls
    : /* empty */
    | decls decl
    ;

decl
    : INT idlist ';'
    ;

idlist
    : ID
    | idlist ',' ID
    ;

stmts
    : /* empty */
    | stmts stmt
    ;

stmt
    : expr ';'    { gen($1); }
    ;

expr
    : ID '=' expr     { $$ = make_node("=", make_leaf($1), $3); }
    | expr '+' term   { $$ = make_node("+", $1, $3); }
    | expr '-' term   { $$ = make_node("-", $1, $3); }
    | term            { $$ = $1; }
    ;

term
    : term '*' factor { $$ = make_node("*", $1, $3); }
    | term '/' factor { $$ = make_node("/", $1, $3); }
    | factor          { $$ = $1; }
    ;

factor
    : '(' expr ')'    { $$ = $2; }
    | ID               { $$ = make_leaf($1); }
    | NUM              {
                          char buf[32];
                          sprintf(buf, "%d", $1);
                          $$ = make_leaf(strdup(buf));
                       }
    ;

%%

int main(void) {
    printf("-----------------------------------\n");
    printf("Pos Operator Arg1 Arg2 Result\n");
    printf("-----------------------------------\n");
    yyparse();
    printf("-----------------------------------\n");
    return 0;
}
