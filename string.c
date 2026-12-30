#include "lexer.h"

void validStringLiteral(FILE *fp, char buffer[], char ch)
{
    int i = 0;

    while ((ch = fgetc(fp)) != EOF && ch != '"')
    {
        if (ch == '\n')
        {
            printf(RED "Lexical Error at line %d: Unterminated string\n" RESET, currentLine);
            return;
        }

        buffer[i++] = ch;  // Increment i
    }

    buffer[i] = '\0';

    printf(GREEN "String Literal : " RESET "\"%s\"\n", buffer);
}
void validCharLiteral(FILE *fp, char buffer[], char ch)
{
    char c1,c2;
    c1=fgetc(fp);   // character inside quotes
    c2=fgetc(fp);   // should be closing '

    // Check for end of file or newline
    if(c2 !='\'')
    {
         printf(RED"Lexical Error at line %d: Invalid char literal\n"RESET, currentLine);

        // Skip until closing ' or newline (error recovery)
        while (c2 != '\'' && c2 != '\n' && c2 != EOF)
            c2 = fgetc(fp);
        return;
    }
    //valid char literal
    printf(GREEN"Character Literal : "RESET" %c\n",c1);
}