#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TERMS  20
#define MAX_INPUT 256
#define STACK_SZ  256

char terms[MAX_TERMS];
int n_term;

char rel[MAX_TERMS][MAX_TERMS];

char stack_[STACK_SZ];
int top = -1;

int t_index(char c) {
    for (int i = 0; i < n_term; i++)
        if (terms[i] == c) return i;
    return -1;
}

void push(char c) { stack_[++top] = c; }
char pop_ ()      { return stack_[top--]; }

char top_term() {
    for (int i = top; i >= 0; --i) {
        if (t_index(stack_[i]) >= 0) return stack_[i];
    }
    return '\0';
}

int main() {
    printf("Enter the no. of terminals: ");
    scanf("%d", &n_term);
    getchar(); 

    printf("Enter the terminals (no spaces): ");
    for (int i = 0; i < n_term; i++) {
        terms[i] = getchar();
    }
    getchar(); 
    printf("\nEnter the table values (use < , > or = ).\n");
    for (int i = 0; i < n_term; i++) {
        for (int j = 0; j < n_term; j++) {
            printf("Enter relation for %c %c : ", terms[i], terms[j]);
            char c = getchar();
            while (c==' '||c=='\n') c = getchar();
            rel[i][j] = c;
            getchar();
        }
    }

    printf("\n**** OPERATOR PRECEDENCE TABLE ****\n\n   ");
    for (int i = 0; i < n_term; i++) {
        printf("  %c", terms[i]);
    }
    printf("\n------------------------------------\n");
    for (int i = 0; i < n_term; i++) {
        printf(" %c |", terms[i]);
        for (int j = 0; j < n_term; j++) {
            printf("  %c", rel[i][j]);
        }
        printf("\n");
    }

    char input[MAX_INPUT];
    printf("\nEnter the input string (end with %c): ", terms[n_term-1]);
    fgets(input, MAX_INPUT, stdin);
    int in_len = strlen(input);
    if (input[in_len-1]=='\n') input[--in_len] = '\0';
    char expr[MAX_INPUT];
    int  e = 0;
    for (int i = 0; i < in_len; ) {
        if (isalnum(input[i])) {
            expr[e++] = 'i';
            while (i<in_len && isalnum(input[i])) i++;
        } else {
            expr[e++] = input[i++];
        }
    }
    expr[e] = '\0';

    push(terms[n_term - 1]);
    int ip = 0;
    printf("\n%-12s %-16s %s\n", "STACK", "INPUT STRING", "ACTION");
    printf("------------------------------------------------\n");

    while (1)
    {
        if (top == 1 && stack_[0] == terms[n_term - 1] && expr[ip] == terms[n_term - 1])
        {
            printf("%-12s %-16s %s\n",
                   "$",
                   "$",
                   "String is accepted");
            break;
        }

        char stack_str[STACK_SZ] = "";
        {
            int pos = 0;
            for (int i = 0; i <= top; i++)
            {
                if (stack_[i] == 'N')
                    continue;
                stack_str[pos++] = stack_[i];
                int j = i + 1;
                while (j <= top && stack_[j] == 'N')
                    j++;
                if (j <= top)
                    stack_str[pos++] = ' ';
            }
            stack_str[pos] = '\0';
        }

        char in_str[MAX_INPUT] = "";
        {
            int pos = 0;
            for (int k = ip; expr[k]; k++)
            {
                in_str[pos++] = expr[k];
                if (expr[k + 1])
                    in_str[pos++] = ' ';
            }
            in_str[pos] = '\0';
        }

        char a = expr[ip];
        char t = top_term();
        int ti = t_index(t), ai = t_index(a);
        char act = (ti >= 0 && ai >= 0) ? rel[ti][ai] : '#';

        char action_desc[16];
        if (act == '<' || act == '=')
        {
            snprintf(action_desc, sizeof(action_desc), "Shift %c", a);
            push(a);
            ip++;
        }
        else if (act == '>')
        {
            if (stack_[top] == 'i')
            {
                pop_();
                push('N');
            }
            else if (top >= 2 && stack_[top] == 'N' && strchr("+-*/", stack_[top - 1]) && stack_[top - 2] == 'N')
            {
                pop_();
                pop_();
                pop_();
                push('N');
            }
            else if (top >= 2 && stack_[top] == 'N' && stack_[top - 1] == '(' && stack_[top - 2] == 'N')
            {
                pop_();
                pop_();
                pop_();
                push('N');
            }
            strcpy(action_desc, "Reduce");
        }
        else
        {
            strcpy(action_desc, "Error");
        }

        printf("%-12s %-16s %s\n",
               stack_str,
               in_str,
               action_desc);
    }

    return 0;
}
