#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PROD     100
#define MAX_SYM      50

//stores a production's left-hand side
typedef struct {
    char lhs;
    int  n_alt;
    char *alt[MAX_PROD];
} Prod;

Prod prods[MAX_PROD];
int n_prod = 0;

char nonterms[MAX_SYM];
int  n_non = 0;

char terms[MAX_SYM];
int  n_term = 0;

int FIRST[MAX_SYM][256];
int FOLLOW[MAX_SYM][256];

int idx_nt(char A) {
    for (int i = 0; i < n_non; ++i)
        if (nonterms[i] == A) return i;
    nonterms[n_non++] = A;
    return n_non-1;
}

int is_nt(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_tm(char c) {
    if (c == '#' ) return 1;
    for (int i = 0; i < n_term; ++i)
        if (terms[i] == c) return 1;
    return 0;
}

void add_term(char c) {
    if (!is_tm(c)) terms[n_term++] = c;
}

void add_FIRST(int A, char c) {
    if (!FIRST[A][(unsigned char)c]) {
        FIRST[A][(unsigned char)c] = 1;
    }
}

void add_FOLLOW(int A, char c) {
    if (!FOLLOW[A][(unsigned char)c]) {
        FOLLOW[A][(unsigned char)c] = 1;
    }
}

void read_grammar() {
    char line[256];
    while (fgets(line, sizeof(line), stdin)) {
        if (!strchr(line, '=')) continue;
        Prod *p = &prods[n_prod++];
        p->lhs = line[0];
        idx_nt(p->lhs);
        char *rhs = strchr(line, '=')+1;
        rhs[strcspn(rhs, "\r\n")] = '\0';
        p->n_alt = 0;
        char *tok = strtok(rhs, "|");
        while (tok) {
            p->alt[p->n_alt++] = strdup(tok);
            tok = strtok(NULL, "|");
        }
    }
}

void collect_terminals() {
    for (int i = 0; i < n_prod; ++i) {
        for (int j = 0; j < prods[i].n_alt; ++j) {
            for (char *s = prods[i].alt[j]; *s; ++s) {
                if (!is_nt(*s))
                    add_term(*s);
            }
        }
    }
    add_term('$');
}

void compute_FIRST() {
    int changed;
    do {
        changed = 0;
        for (int i = 0; i < n_prod; ++i) {
            int A = idx_nt(prods[i].lhs);
            for (int j = 0; j < prods[i].n_alt; ++j) {
                char *s = prods[i].alt[j];
                int k = 0, allow_eps = 1;
                while (s[k] && allow_eps) {
                    allow_eps = 0;
                    char c = s[k++];
                    if (is_nt(c)) {
                        int B = idx_nt(c);
                        for (int t = 0; t < n_term; ++t) {
                            char tm = terms[t];
                            if (FIRST[B][(unsigned char)tm] && tm != '#') {
                                if (!FIRST[A][(unsigned char)tm]) {
                                    FIRST[A][(unsigned char)tm] = 1;
                                    changed = 1;
                                }
                            }
                        }
                        if (FIRST[B]['#']) allow_eps = 1;
                    } else {
                        if (!FIRST[A][(unsigned char)c]) {
                            FIRST[A][(unsigned char)c] = 1;
                            changed = 1;
                        }
                    }
                }
                if (allow_eps) {
                    if (!FIRST[A]['#']) {
                        FIRST[A]['#'] = 1;
                        changed = 1;
                    }
                }
            }
        }
    } while (changed);
}

void compute_FOLLOW() {
    add_FOLLOW(idx_nt(prods[0].lhs), '$');

    int changed;
    do {
        changed = 0;
        for (int i = 0; i < n_prod; ++i) {
            int A = idx_nt(prods[i].lhs);
            for (int j = 0; j < prods[i].n_alt; ++j) {
                char *s = prods[i].alt[j];
                for (int k = 0; s[k]; ++k) {
                    if (is_nt(s[k])) {
                        int B = idx_nt(s[k]);
                        int allow_eps = 1;
                        int m = k+1;
                        while (s[m] && allow_eps) {
                            allow_eps = 0;
                            char c = s[m++];
                            if (is_nt(c)) {
                                int C = idx_nt(c);
                                for (int t = 0; t < n_term; ++t) {
                                    char tm = terms[t];
                                    if (FIRST[C][(unsigned char)tm] && tm != '#') {
                                        if (!FOLLOW[B][(unsigned char)tm]) {
                                            FOLLOW[B][(unsigned char)tm] = 1;
                                            changed = 1;
                                        }
                                    }
                                }
                                if (FIRST[C]['#']) allow_eps = 1;
                            } else {
                                if (!FOLLOW[B][(unsigned char)c]) {
                                    FOLLOW[B][(unsigned char)c] = 1;
                                    changed = 1;
                                }
                            }
                        }
                        if (allow_eps) {
                            for (int t = 0; t < 256; ++t) {
                                if (FOLLOW[A][t] && !FOLLOW[B][t]) {
                                    FOLLOW[B][t] = 1;
                                    changed = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    } while (changed);
}//idx_nt- gets index of a non-terminal, adding it if new

int main() {
    read_grammar();
    collect_terminals();
    compute_FIRST();
    compute_FOLLOW();

    // counts transitions
    int total = 0;
    for (int i = 0; i < n_prod; ++i) total += prods[i].n_alt;

    printf("Transitions Read: (%d)\n", total);
    for (int i = 0; i < n_prod; ++i)
        for (int j = 0; j < prods[i].n_alt; ++j)
            printf("%c=%s\n", prods[i].lhs, prods[i].alt[j]);

    printf("Non-Terminals Encountered: (%d)\n", n_non);
    for (int i = 0; i < n_non; ++i) {
        printf("%c ", nonterms[i]);
    }
    printf("\n");

    printf("Terminals Encountered: (%d)\n", n_term);
    for (int i = 0; i < n_term; ++i) {
        printf("%c ", terms[i]);
    }
    printf("\n\n");

    // FIRST
    for (int i = 0; i < n_non; ++i) {
        printf("First(%c) = { ", nonterms[i]);
        int first = 1;
        if (FIRST[i]['#']) {
            printf("#");
            first = 0;
        }
        for (int t = 0; t < n_term; ++t) {
            char tm = terms[t];
            if (tm!='#' && FIRST[i][(unsigned char)tm]) {
                if (!first) printf(", ");
                printf("%c", tm);
                first = 0;
            }
        }
        printf(" }\n");
    }
    printf("\n");

    // FOLLOW
    for (int i = 0; i < n_non; ++i) {
        printf("Follow(%c) = { ", nonterms[i]);
        int first = 1;
        if (FOLLOW[i]['$']) {
            printf("$");
            first = 0;
        }
        for (int t = 0; t < n_term; ++t) {
            char tm = terms[t];
            if (FOLLOW[i][(unsigned char)tm] && tm!='$') {
                if (!first) printf(", ");
                printf("%c", tm);
                first = 0;
            }
        }
        printf(" }\n");
    }

    return 0;
}
