#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 200

int isOpeningBracket(char ch) {
    return (ch == '(' || ch == '{' || ch == '[');
}

int isClosingBracket(char ch) {
    return (ch == ')' || ch == '}' || ch == ']');
}

int isMatchingPair(char open, char close) {
    if (open == '(' && close == ')') return 1;
    if (open == '{' && close == '}') return 1;
    if (open == '[' && close == ']') return 1;
    return 0;
}

int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '^');
}

int precedence(char op) {
    switch (op) {
        case '^': return 3;
        case '*':
        case '/':
        case '%': return 2;
        case '+':
        case '-': return 1;
        default:  return 0;
    }
}

int validateExpression(char *exp) {
    char stack[MAX];
    int top = -1;
    int len = strlen(exp);
    int expectOperand = 1;

    if (len == 0) return 0;

    for (int i = 0; i < len; i++) {
        char ch = exp[i];

        if (isspace(ch)) continue;

        if (isalnum(ch)) {
            if (!expectOperand) return 0;
            expectOperand = 0;
        } else if (isOpeningBracket(ch)) {
            if (!expectOperand) return 0;
            stack[++top] = ch;
        } else if (isClosingBracket(ch)) {
            if (expectOperand) return 0;
            if (top == -1 || !isMatchingPair(stack[top], ch)) return 0;
            top--;
        } else if (isOperator(ch)) {
            if (expectOperand) return 0;
            expectOperand = 1;
        } else {
            return 0;
        }
    }

    if (top != -1 || expectOperand) {
        return 0;
    }
    return 1;
}

void infixToPostfix(char *infix, char *postfix) {
    char stack[MAX];
    int top = -1;
    int k = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isspace(ch)) continue;

        if (isalnum(ch)) {
            postfix[k++] = ch;
        } else if (isOpeningBracket(ch)) {
            stack[++top] = ch;
        } else if (isClosingBracket(ch)) {
            while (top != -1 && !isOpeningBracket(stack[top])) {
                postfix[k++] = stack[top--];
            }
            if (top != -1) top--;
        } else if (isOperator(ch)) {

            while (top != -1 && isOperator(stack[top])) {
                if ((ch == '^' && precedence(ch) < precedence(stack[top])) ||
                    (ch != '^' && precedence(ch) <= precedence(stack[top]))) {
                    postfix[k++] = stack[top--];
                } else {
                    break;
                }
            }
            stack[++top] = ch;
        }
    }

    while (top != -1) {
        postfix[k++] = stack[top--];
    }
    postfix[k] = '\0';
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter Infix Expression: ");
    if (scanf(" %[^\n]", infix) != 1) {
        printf("Error reading input.\n");
        return 1;
    }

    printf("\n--- Validation ---\n");
    if (!validateExpression(infix)) {
        printf("Invalid Infix Expression! Check operator syntax or bracket matching.\n");
        return 0;
    }

    printf("Syntax Status: VALID\n");
    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);

    return 0;
}
