#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD   100
#define MAX_SYM     50
#define MAX_BUF   256

typedef struct {
    char lhs;      
    char *rhs;       
} Prod;

Prod prods[MAX_PROD];
int  n_prods = 0;

char nonterms[MAX_SYM]; int n_non = 0;
char terms   [MAX_SYM]; int n_term= 0;

int FIRST [MAX_SYM][256];
int FOLLOW[MAX_SYM][256];
int table[MAX_SYM][MAX_SYM];
char stack_mem[MAX_BUF];
int  top = 0;

int nt_index(char A) {
    for (int i = 0; i < n_non; i++) if (nonterms[i]==A) return i;
    nonterms[n_non++]=A; return n_non-1;
}
int t_index(char a) {
    for (int i = 0; i < n_term; i++) if (terms[i]==a) return i;
    terms[n_term++]=a; return n_term-1;
}
int is_nonterm(char c){ return c>='A'&&c<='Z'; }

void read_grammar(const char *fn){
    char buf[MAX_BUF];
    FILE *f = fopen(fn,"r");
    while(f&&fgets(buf,MAX_BUF,f)){
        if(!strchr(buf,'-')) continue;
        char L = buf[0]; nt_index(L);
        char *r = strchr(buf,'>')+1;
        r[strcspn(r,"\r\n")]=0;
        for(char *tok=strtok(r,"|"); tok; tok=strtok(NULL,"|")){
            prods[n_prods].lhs=L;
            prods[n_prods].rhs=strdup(tok);
            n_prods++;
        }
    }
    if(f) fclose(f);
}

void collect_terms(){
    for(int i=0;i<n_prods;i++){
        for(char *s=prods[i].rhs;*s;s++){
            if(!is_nonterm(*s) && *s!='#') t_index(*s);
        }
    }
    t_index('$');
}

void compute_FIRST(){
    int changed;
    do{ //loops through all, adding first 
        changed=0;
        for(int i=0;i<n_prods;i++){
            int A=nt_index(prods[i].lhs);
            char *r=prods[i].rhs;
            int canEps=1;
            for(int k=0; r[k] && canEps; k++){
                canEps=0;
                char c=r[k];
                if(is_nonterm(c)){
                    int B=nt_index(c);
                    for(int t=0;t<n_term;t++){
                        char tm=terms[t];
                        if(FIRST[B][(unsigned char)tm] && tm!='#'){
                            if(!FIRST[A][(unsigned char)tm]){
                                FIRST[A][(unsigned char)tm]=1; changed=1;
                            }
                        }
                    }// checking if B creates eplsion 
                    if(FIRST[B]['#']) canEps=1;
                } else {
                    if(!FIRST[A][(unsigned char)c]){
                        FIRST[A][(unsigned char)c]=1; changed=1;
                    }
                }
            }
            if(canEps){
                if(!FIRST[A]['#']){
                    FIRST[A]['#']=1; changed=1;
                }
            }
        }
    }while(changed);
}

void compute_FOLLOW(){
    FOLLOW[0]['$']=1;     
    int changed;
    do{
        changed=0;
        for(int i=0;i<n_prods;i++){
            int A=nt_index(prods[i].lhs);
            char *r=prods[i].rhs;
            for(int k=0; r[k]; k++){ // scan each symbol in rhs
                char c=r[k];
                if(is_nonterm(c)){
                    int B=nt_index(c);
                    int canEps=1;
                    for(int m=k+1; r[m] && canEps; m++){
                        canEps=0;
                        char d=r[m];
                        if(is_nonterm(d)){
                            int C=nt_index(d);
                            for(int t=0;t<n_term;t++){
                                char tm=terms[t];
                                if(FIRST[C][(unsigned char)tm] && tm!='#'){
                                    if(!FOLLOW[B][(unsigned char)tm]){
                                        FOLLOW[B][(unsigned char)tm]=1; changed=1;
                                    }
                                }
                            }
                            if(FIRST[C]['#']) canEps=1;
                        } else {
                            if(!FOLLOW[B][(unsigned char)d]){
                                FOLLOW[B][(unsigned char)d]=1; changed=1;
                            }
                        }
                    }
                    if(canEps){
                        for(int x=0;x<256;x++){
                            if(FOLLOW[A][x] && !FOLLOW[B][x]){
                                FOLLOW[B][x]=1; changed=1;
                            }
                        }
                    }
                }
            }
        }
    }while(changed);
}

void build_table(){
    for(int i=0;i<n_non;i++)
      for(int j=0;j<n_term;j++)
        table[i][j]=-1;

    for(int i=0;i<n_prods;i++){
        int A=nt_index(prods[i].lhs);
        char *r=prods[i].rhs;
        int canEps=1;
        for(int k=0; r[k] && canEps; k++){
            canEps=0;
            char c=r[k];
            if(is_nonterm(c)){
                int B=nt_index(c);
                for(int t=0;t<n_term;t++){
                    char tm=terms[t];
                    if(FIRST[B][(unsigned char)tm] && tm!='#')
                        table[A][t]=i;
                }
                if(FIRST[B]['#']) canEps=1;
            } else {
                table[A][t_index(c)] = i;
            }
        }
        if(canEps){
            for(int t=0;t<n_term;t++){
                char tm=terms[t];
                if(FOLLOW[A][(unsigned char)tm])
                    table[A][t]=i;
            }
        }
    }
}

void print_info(){
    for(int i=0;i<n_non;i++){
        printf("FIRST(%c) = { ", nonterms[i]);
        int first=1;
        for(int t=0;t<n_term;t++){
            char tm=terms[t];
            if(FIRST[i][(unsigned char)tm] && tm!='#'){
                if(!first) printf(", ");
                printf("%c", tm); first=0;
            }
        }
        printf(" }\n");
    }
    for(int i=0;i<n_non;i++){
        printf("FOLLOW(%c) = { ", nonterms[i]);
        int first=1;
        for(int t=0;t<n_term;t++){
            char tm=terms[t];
            if(FOLLOW[i][(unsigned char)tm]){
                if(!first) printf(", ");
                printf("%c", tm); first=0;
            }
        }
        printf(" }\n");
    }
    //create parse table
    printf("\nPredictive Parsing Table:\n   ");
    for(int t=0;t<n_term;t++) printf("  %c", terms[t]);
    printf("\n   --------------------------------\n");
    for(int i=0;i<n_non;i++){
        printf(" %c|", nonterms[i]);
        for(int t=0;t<n_term;t++){
            int p=table[i][t];
            if(p>=0)
                printf(" %c->%s", prods[p].lhs, prods[p].rhs);
            else
                printf("    _");
        }
        printf("\n");
    }
    printf("\n");
}

void parse_input(char *in){
    char input[MAX_BUF];
    strcpy(input,in);
    int len=strlen(input);
    input[len++]='$'; input[len]=0;

    char stack[MAX_BUF]; int top=0;
    stack[top++]='$';
    stack[top++]=nonterms[0];

    printf("Parsing sequence and actions\n");
    printf("STACK    INPUT    ACTION\n");
    printf("--------------------------\n");

    int ip=0;
    while(1){
        for(int i=0;i<top;i++) printf("%c", stack[i]);
        printf("  ");
        for(int i=ip;i<len;i++) printf("%c", input[i]);
        printf("  ");

        char X=stack[--top], a=input[ip];
        if(X==a && X=='$'){
            printf("Parsed successfully.\n");
            break;
        }
        if(X==a){
            printf("Reduced: %c\n", a);
            ip++;
        } else if(is_nonterm(X)){
            int ni=nt_index(X), ti=t_index(a);
            int p=table[ni][ti];
            if(p<0){ printf("Error\n"); return; }
            printf("Shift: %c->%s\n", prods[p].lhs, prods[p].rhs);
            for(int k=strlen(prods[p].rhs)-1;k>=0;k--)
                stack[top++]=prods[p].rhs[k];
        } else {
            printf("Error\n"); return;
        }
    }
}

int main(){
    read_grammar("input5.txt");
    collect_terms();
    compute_FIRST();
    compute_FOLLOW();
    build_table();
    print_info();

    char buf[MAX_BUF];
    printf("Enter string to parse: ");
    if(fgets(buf,MAX_BUF,stdin)){
        buf[strcspn(buf,"\r\n")]=0;
        parse_input(buf);
    }
    return 0;
}
