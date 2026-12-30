#include "lexer.h"

void handleHex(FILE *fp,char *buffer,char prefix)
{
    int i=0;
    char ch;

    buffer[i++]='0';
    buffer[i++]=prefix;

    while(( ch = fgetc(fp)) != EOF && isxdigit(ch))
    {
        buffer[i++]=ch;
        currentCol++;
    }
    buffer[i]='\0';

    if(i==2)
    {
        printf(RED"Lexical Error at line %d: Hex missing digits\n"RESET,currentLine);
        
    }
    else
    {
      printf(GREEN"Hex Number : "RESET" %s\n",buffer);
    }
    
    if(ch != EOF )
    ungetc(ch,fp);
}

void handleOctal(FILE *fp, char *buffer, char prefix)
{
    int i = 0;
    char ch;

    buffer[i++] = '0';

    if (prefix == 'o' || prefix == 'O')
    {
        buffer[i++] = prefix;
    }
    else
    {
        buffer[i++] = prefix;
    }

    while ((ch = fgetc(fp)) != EOF && ch >= '0' && ch <= '7')
    {
        buffer[i++] = ch;
        currentCol++;
    }

    buffer[i] = '\0';

    if (i == 2 && (prefix == 'o' || prefix == 'O'))
    {
        printf(RED"Lexical Error: Octal missing digits\n"RESET);
    }
    else if (ch == '8' || ch == '9')
    {
        printf(RED"Lexical Error: Invalid octal number %s%c\n"RESET, buffer, ch);
    }
    else
    {
        printf(GREEN"Octal Number : "RESET" %s\n", buffer);
    }

    if (ch != EOF)
        ungetc(ch, fp);
}

void handleBinary(FILE *fp, char *buffer,char prefix)
{
    int i=0;
    char ch;

    
    buffer[i++] = '0';
    buffer[i++] = prefix;

    while ((ch = fgetc(fp)) != EOF && (ch == '0' || ch == '1'))
    {
        buffer[i++] = ch;
        currentCol++;
    }

    buffer[i] = '\0';

    if (i == 2)
        printf(RED"Lexical Error at line %d: Binary missing digits\n"RESET, currentLine);
    else
        printf(GREEN"Binary Number : "RESET" %s\n", buffer);

    if (ch != EOF) ungetc(ch, fp);

}
void handleDecimal(FILE *fp,char *buffer,char ch)
{
    int i=0,dot=0;
    buffer[i++]=ch;

    while((ch = fgetc(fp)) !=EOF)
    {
        if(isdigit(ch))
        buffer[i++]=ch;

        else if(ch=='.' && !dot)
        {
            dot=1;
            buffer[i++]=ch;
        }
        else
        {
            break;
        }
    }
    buffer[i]='\0';

    if(dot)
    {
        printf(GREEN"Decimal Number : "RESET" %s\n", buffer);
    }
    else
    {
        printf(GREEN"Integer Number : "RESET" %s\n", buffer);
    }

    if (ch != EOF) ungetc(ch, fp);
}

void handleDigit(FILE *fp, char *buffer, char ch)
{
    if (ch == '0')
    {
        char next = fgetc(fp);

        if (next == 'x' || next == 'X')
        {
            handleHex(fp, buffer, next);
            return;
        }

        if (next == 'b' || next == 'B')
        {
            handleBinary(fp, buffer, next);
            return;
        }

        if (next == 'o' || next == 'O')
        {
            handleOctal(fp, buffer, next);
            return;
        }

        if (next >= '0' && next <= '7')
        {
            handleOctal(fp, buffer, next);
            return;
        }

        if (next >= '8' && next <= '9')
        {
            buffer[0] = '0';
            buffer[1] = next;
            buffer[2] = '\0';

            printf(RED"Lexical Error: Invalid octal number %s\n"RESET, buffer);
            return;
        }

        if (next != EOF)
            ungetc(next, fp);
    }

    handleDecimal(fp, buffer, ch);
}
