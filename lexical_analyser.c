#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_TOKEN_SIZE 100
#define MAX_TOKENS     1000

//keywords for c
const char *keywords[] = {
    "break","char","const","continue","default",
    "double","else","enum","float","for",
    "if","int","long","return","short",
    "sizeof","static","switch","union",
    "void","while"
};
const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

int is_keyword(const char *tok) {
    for (int i = 0; i < num_keywords; i++)
        if (strcmp(tok, keywords[i]) == 0)
            return 1;
    return 0;
}
//passing in the input file
int main() {
    FILE *fp = fopen("input.c", "r");
    if (!fp) {
        perror("input.c");
        return 1;
    }

    char token[MAX_TOKEN_SIZE];
    int idx;

    // store tokens in arrays
    char keywords_found[MAX_TOKENS][MAX_TOKEN_SIZE]; int kw_count = 0;
    char identifiers   [MAX_TOKENS][MAX_TOKEN_SIZE]; int id_count = 0;
    char constants     [MAX_TOKENS][MAX_TOKEN_SIZE]; int cn_count = 0;
    char operators     [MAX_TOKENS];                   int op_count = 0;
    char symbols       [MAX_TOKENS];                   int sym_count = 0;

    int c;
    //Main loop to read each character from input and classify
    while ((c = fgetc(fp)) != EOF) {
        //skipping over whitespace
        if (isspace(c)) continue;

        //check if slash is the start of a comment
        if (c == '/') {
            int next = fgetc(fp);
            if (next == '/') {
                // Single-line comment
                while ((c = fgetc(fp)) != EOF && c != '\n');
                continue;
            } else if (next == '*') {
                // Multi-line comment
                int prev = 0;
                while ((c = fgetc(fp)) != EOF) {
                    if (prev == '*' && c == '/') break;
                    prev = c;
                }
                continue;
            } else {
                ungetc(next, fp);
                operators[op_count++] = '/';
                continue;
            }
        }

        // check for keyword or identifier starting with a letter and build token
        if (isalpha(c)) {
            idx = 0;
            token[idx++] = c;
            while ((c = fgetc(fp)) != EOF && isalnum(c)) {
                token[idx++] = c;
            }
            token[idx] = '\0';
            if (c != EOF) ungetc(c, fp);

            if (is_keyword(token)) {
                strcpy(keywords_found[kw_count++], token);
            } else {
                strcpy(identifiers[id_count++], token);
            }
            continue;
        }

        //create constant token and check for float or int 
        if (isdigit(c)) {
            idx = 0;
            int is_float = 0;
            token[idx++] = c;
            while ((c = fgetc(fp)) != EOF &&
                  (isdigit(c) || (c == '.' && !is_float))) {
                if (c == '.') is_float = 1;
                token[idx++] = c;
            }
            token[idx] = '\0';
            if (c != EOF) ungetc(c, fp);
            strcpy(constants[cn_count++], token);
            continue;
        }

        //operators
        if (strchr("+-*/=%", c)) {
            operators[op_count++] = c;
            continue;
        }

        //symbols
        if (strchr(",;(){}[]", c)) {
            symbols[sym_count++] = c;
            continue;
        }
    }
    fclose(fp);

    //print tokens by grouping
    printf("Constants: [");
    for (int i = 0; i < cn_count; i++)
        printf("'%s'%s", constants[i], i+1<cn_count?" ":"");
    printf("]\n");

    printf("KeyWord: [");
    for (int i = 0; i < kw_count; i++)
        printf("'%s'%s", keywords_found[i], i+1<kw_count?" ":"");
    printf("]\n");

    printf("Identifier: [");
    for (int i = 0; i < id_count; i++)
        printf("'%s'%s", identifiers[i], i+1<id_count?" ":"");
    printf("]\n");

    printf("Operators: [");
    for (int i = 0; i < op_count; i++)
        printf("'%c'%s", operators[i], i+1<op_count?" ":"");
    printf("]\n");

    printf("Symbols: [");
    for (int i = 0; i < sym_count; i++)
        printf("'%c'%s", symbols[i], i+1<sym_count?" ":"");
    printf("]\n");

    return 0;
}
