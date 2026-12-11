#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include "lexer.h"

ListNode* newTokenNode(
    Token token,
    TokenType type
) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    node->token = token;
    node->type = type;
    node->next = NULL;
    return node;
}

double intPart = 0;
double fracPart = 0;
int fracPos = 1;

ListNode* runLexer(
    char *expression
) {
    LexerState state = IDLE;
    ListNode* head = newTokenNode((Token){}, NONE); /* 表头为空 */
    ListNode* currentNode = head;
    int position = 0;
    int expressionLength = strlen(expression);

    while (position < expressionLength) {
        char currentChar = expression[position];
        switch (state) {
            case IDLE:
                if (currentChar == '(') {
                    /* 左括号 */
                    currentNode->next = newTokenNode((Token){}, LEFT_BRACKET);
                    currentNode->next->prev = currentNode;
                    currentNode = currentNode->next;
                    state = BRACKETS;
                } else if (currentChar == ')') {
                    /* 右括号 */
                    currentNode->next = newTokenNode((Token){}, RIGHT_BRACKET);
                    currentNode->next->prev = currentNode;
                    currentNode = currentNode->next;
                    state = BRACKETS;
                } else if (isdigit(currentChar)) {
                    intPart = 0;
                    position--;
                    state = INTEGER;
                } else if (currentChar == '.') {
                    intPart = 0;
                    state = POINT;
                    position--;
                } else if (
                    currentChar == '+' || 
                    currentChar == '-' ||
                    currentChar == '*' || 
                    currentChar == '/' ||
                    currentChar == '%'
                ) {
                    /* 运算符 */
                    currentNode->next = newTokenNode((Token){.op = currentChar}, OPERATOR);
                    currentNode->next->prev = currentNode;
                    currentNode = currentNode->next;
                    state = OPERATORS;
                } else if (currentChar == ' ') {
                    /* 空格 */
                } else {
                    printf("SyntaxError: Unexpected character at position %d\n", position);
                    return NULL;
                }
                break;
            case INTEGER:
                if (isdigit(currentChar)) {
                    /* 下一位还是数字 */
                    intPart = intPart * 10 + (currentChar - '0');
                } else if (currentChar == '.') {
                    /* 切换到小数状态 */
                    state = POINT;
                    position--;
                } else {
                    currentNode->next = newTokenNode((Token){.number = intPart}, NUMBER);
                    currentNode->next->prev = currentNode;
                    currentNode = currentNode->next;
                    state = IDLE;
                    position--;
                }
                break;
            case POINT:
                /* 下一位需要是数字 */
                if (!isdigit(expression[++position])) {
                    printf("SyntaxError: Unexpected character at position %d\n", position);
                    return NULL;
                }
                fracPart = 0;
                fracPos = 1;
                state = FRACTIONAL;
                position--;
                break;
            case FRACTIONAL:
                if (isdigit(currentChar)) {
                    /* 下一位还是数字 */
                    fracPart += (currentChar - '0') / pow(10, fracPos);
                    fracPos += 1;
                } else {
                    currentNode->next = newTokenNode((Token){.number = intPart + fracPart}, NUMBER);
                    currentNode->next->prev = currentNode;
                    currentNode = currentNode->next;
                    state = IDLE;
                    position--;
                }
                break;
            case OPERATORS:
                if (currentChar == '+' || currentChar == '-' || currentChar == '*' || currentChar == '/') {
                    /* 之前已经添加过一个操作符，并且将其添加到了链表中 */
                    /* 再次遇到操作符，就需要报错 */
                    printf("SyntaxError: Unexpected operator at position %d\n", position);
                    return NULL;
                } else {
                    state = IDLE;
                    position--;
                }
                break;
            case BRACKETS:
                if (currentChar == '(' || currentChar == ')') {
                    /* 再次遇到括号，就需要报错 */
                    printf("SyntaxError: Unexpected bracket at position %d\n", position);
                    return NULL;
                } else {
                    state = IDLE;
                    position--;
                }
        }
        position++;
    }

    /* 在尾部加一个空节点，以避免后续 parser 的空指针问题 */

    currentNode->next = newTokenNode((Token){}, NONE);
    currentNode->next->prev = currentNode;

    return head;
}

void printNodes(
    ListNode* head
) {
    ListNode* currentNode = head->next;
    while (currentNode != NULL) {
        if (currentNode->type == NUMBER) {
            printf("NUM: %g\n", currentNode->token.number);
        } else if (currentNode->type == OPERATOR) {
            printf("OPR: %c\n", currentNode->token.op);
        } else if (currentNode->type == LEFT_BRACKET) {
            printf("LBR: (\n");
        } else if (currentNode->type == RIGHT_BRACKET) {
            printf("RBR: )\n");
        }
        currentNode = currentNode->next;
    }
}
