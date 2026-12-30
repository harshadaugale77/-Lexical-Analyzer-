#include "lexer.h"

int currentLine=1;
int currentCol=1;

//for brackets
int  l_paren_brac=0,r_paren_brac=0;
int l_curly_brac=0,r_curly_brac=0;
int l_squ_brac=0,r_squ_brac=0;

//keywords
char *keywords[32]={"auto","break","case","char","const","continue","default","do",
    "double","else","enum","extern","float","for","goto","if",
    "int","long","register","return","short","signed","sizeof",
    "static","struct","switch","typedef","union","unsigned",
    "void","volatile","while"
};

//operators

char op1[]= "+-*/%=<>!";
char *op2[] = {"==","!=","<=",">=","++","--","&&","||"};

int main(int argc, char *argv[])
{
    FILE *fp;
    char ch,buffer[MAX_LEN];

    if(argc !=2)
    {
        printf("Usage: ./lexer <file.c>\n");
        return 1;
    }

     fp = fopen(argv[1], "r");
    if (fp==NULL)
    {
        printf(RED"File open error\n"RESET);
        return 1;
    }
     printf("===== LEXICAL ANALYSIS START =====\n\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        // SKIP PREPROCESSOR LINES (#include etc.) 
        if (ch == '#')
        {
            while ((ch = fgetc(fp)) != '\n' && ch != EOF);
            currentLine++;
            currentCol = 1;
            continue;
        }
         if (ch == '\n')
        {
            currentLine++;
            currentCol = 1;
            continue;
        }

        if (isspace(ch))
        {
            currentCol++;
            continue;
        }
          if (isalpha(ch) || ch == '_')
            handleKeywords(fp, buffer, ch);

        else if (isdigit(ch))
            handleDigit(fp, buffer, ch);

        else if (ch == '"')
            validStringLiteral(fp, buffer, ch);

        else if (ch == '\'')
            validCharLiteral(fp, buffer, ch);

        else if (isOperator(ch))
             handleOperator(fp, buffer, ch);

        else if (strchr("(){}[];,", ch))
            handleDelimiter(ch);

        else
            printf(RED"Lexical Error at line %d, col %d: '%c'\n"RESET,
                   currentLine, currentCol, ch);

        currentCol++;
    }
    checkUnmatchedBrackets();

    printf("\n===== LEXICAL ANALYSIS END =====\n");
    fclose(fp);
    return 0;

}