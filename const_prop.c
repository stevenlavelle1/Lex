#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INSN 1000
#define MAX_NAME 32

// structuring from sample
typedef struct {
    char op[MAX_NAME], a1[MAX_NAME], a2[MAX_NAME], res[MAX_NAME];
} Instr;

typedef struct {
    char name[MAX_NAME];
    int  value;
    int  is_const;
} ConstEntry;

ConstEntry consts[MAX_INSN];
int n_consts = 0;

ConstEntry *get_const(const char *name) {
    for (int i = 0; i < n_consts; i++)
        if (strcmp(consts[i].name, name) == 0)
            return &consts[i];
    strcpy(consts[n_consts].name, name);
    consts[n_consts].is_const = 0;
    return &consts[n_consts++];
}


int try_propagate(const char *tok, char *buf) {
    char *end;
    long v = strtol(tok, &end, 10);
    if (*end == '\0') {
        sprintf(buf, "%ld", v);
        return 1;
    }
    ConstEntry *e = get_const(tok);
    if (e->is_const) {
        sprintf(buf, "%d", e->value);
        return 1;
    }
    strcpy(buf, tok);
    return 0;
}

int main(void) {
    Instr code[MAX_INSN];
    int    n = 0;
    while (scanf("%31s %31s %31s %31s",
                 code[n].op,
                 code[n].a1,
                 code[n].a2,
                 code[n].res) == 4) {
        n++;
    }
    for (int i = 0; i < n; i++) {
        Instr *ins = &code[i];
        char p1[MAX_NAME], p2[MAX_NAME];
        try_propagate(ins->a1, p1);
        try_propagate(ins->a2, p2);

        if (strcmp(ins->op, "=") == 0 && isdigit(p1[0])) {
            ConstEntry *e = get_const(ins->res);
            e->is_const = 1;
            e->value    = atoi(p1);
            continue;
        }

        int v1, v2;
        int folded = 0;
        if ((strcmp(ins->op,"+")==0 ||
             strcmp(ins->op,"-")==0 ||
             strcmp(ins->op,"*")==0 ||
             strcmp(ins->op,"/")==0) &&
             isdigit(p1[0]) && isdigit(p2[0])) {
            v1 = atoi(p1);
            v2 = atoi(p2);
            int r;
            if (ins->op[0] == '+') r = v1 + v2;
            else if (ins->op[0] == '-') r = v1 - v2;
            else if (ins->op[0] == '*') r = v1 * v2;
            else r = v1 / v2;
            ConstEntry *e = get_const(ins->res);
            e->is_const = 1;
            e->value    = r;
            printf("= %d _ %s\n", r, ins->res);
            folded = 1;
        }

        if (!folded) {
            printf("%s %s %s %s\n",
                   ins->op, p1, p2, ins->res);
        }
    }

    return 0;
}
