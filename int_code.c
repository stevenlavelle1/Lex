#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXTOK   100
#define MAXLEN   256

int main() {
    char line[MAXLEN];
    printf("Enter the expression: ");
    if (!fgets(line, sizeof(line), stdin)) return 0;
    line[strcspn(line, "\r\n")] = 0;

    char *eq = strchr(line, '=');
    if (!eq) { fprintf(stderr,"Missing '='\n"); return 1; }
    *eq = 0;
    char *lhs = line;
    char *rhs = eq+1;

    char *tokens[MAXTOK];
    int   n = 0;
    for (int i = 0; rhs[i]; ) {
        if (isspace(rhs[i])) { i++; continue; }
        if (isalnum(rhs[i])) {
            tokens[n] = malloc(2);
            tokens[n][0] = rhs[i++];
            tokens[n][1] = 0;
            n++;
        } else {
            tokens[n] = malloc(2);
            tokens[n][0] = rhs[i++];
            tokens[n][1] = 0;
            n++;
        }
    }

    char *code[MAXTOK];
    int  ccount = 0;
    int  tempCnt = 0;

    const char *ops1 = "*/";
    const char *ops2 = "+-";
    for (int pass = 0; pass < 2; pass++) {
        const char *ops = (pass==0 ? ops1 : ops2);
        for (int i = 0; i < n; i++) {
            if (strchr(ops, tokens[i][0])) {
                char *L = tokens[i-1];
                char  op = tokens[i][0];
                char *R = tokens[i+1];
                char tmp[16];
                sprintf(tmp, "t%d", ++tempCnt);
                char buf[64];

                sprintf(buf, "%s=%s%c%s", tmp, L, op, R);
                code[ccount++] = strdup(buf);
                free(tokens[i-1]);
                tokens[i-1] = strdup(tmp);
                free(tokens[i]);
                free(tokens[i+1]);
                for (int k = i+2; k < n; k++)
                    tokens[k-2] = tokens[k];
                n -= 2;
                i--;
            }
        }
    }

    char *result = tokens[0];

    printf("Intermediate code:\n");
    for (int i = 0; i < ccount; i++)
        printf("%s\n", code[i]);
    printf("%s=%s\n", lhs, result);

    return 0;
}
