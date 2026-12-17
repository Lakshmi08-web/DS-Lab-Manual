#include <stdio.h>
#include <ctype.h>
#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) { stack[++top] = c; }
char pop() { return stack[top--]; }
char peek() { return stack[top]; }
int isEmpty() { return top == -1; }

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

void infixToPostfix(char infix[], char postfix[]) {
    int i, j = 0;
    for (i = 0; infix[i]; i++) {
        char c = infix[i];
        if (isalnum(c)) postfix[j++] = c;
        else if (c == '(') push(c);
        else if (c == ')') {
            while (!isEmpty() && peek() != '(') postfix[j++] = pop();
            pop();
        } else {
            while (!isEmpty() && precedence(peek()) >= precedence(c))
                postfix[j++] = pop();
            push(c);
        }
    }
    while (!isEmpty()) postfix[j++] = pop();
    postfix[j] = '\0';
}

int evaluate(char postfix[]) {
    int st[MAX], t = -1;
    for (int i = 0; postfix[i]; i++) {
        char c = postfix[i];
        if (isdigit(c)) st[++t] = c - '0';
        else {
            int b = st[t--], a = st[t--];
            if (c == '+') st[++t] = a + b;
            if (c == '-') st[++t] = a - b;
            if (c == '*') st[++t] = a * b;
            if (c == '/') st[++t] = a / b;
        }
    }
    return st[t];
}

int main() {
    char infix[MAX], postfix[MAX];
    printf("Enter infix (single digit, no spaces): ");
    scanf("%s", infix);
    infixToPostfix(infix, postfix);
    printf("Postfix: %s\n", postfix);
    printf("Result: %d\n", evaluate(postfix));
    return 0;
}
