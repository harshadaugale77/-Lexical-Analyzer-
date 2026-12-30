#include "lexer.h"

// LIFO (Last In, First Out)
char brackets[100];
int top = -1;

void handleDelimiter(char ch)
{
    if (ch == '(' || ch == '{' || ch == '[')
    {
        brackets[++top] = ch;
        printf(GREEN"Delimiter : "RESET" %c\n", ch);
    }
    else if (ch == ')' || ch == '}' || ch == ']')
    {
        if (top == -1)
        {
            printf(RED"ERROR: Unmatched closing bracket '%c'\n"RESET, ch);
        }
        else if ((ch == ')' && brackets[top] == '(') ||
                 (ch == '}' && brackets[top] == '{') ||
                 (ch == ']' && brackets[top] == '['))
        {
            top--;
            printf(GREEN"Delimiter : "RESET" %c\n", ch);
        }
        else
        {
            printf(RED"ERROR: Incorrect bracket order '%c'\n"RESET, ch);
        }
    }
    else
    {
        printf(GREEN"Delimiter : "RESET" %c\n", ch);
    }
}

void checkUnmatchedBrackets(void)
{
    if (top != -1)
        printf(RED"ERROR: Unmatched opening bracket '%c'\n"RESET, brackets[top]);
}