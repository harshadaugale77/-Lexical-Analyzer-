/*
 * Project Name : Lexical Analyzer
 * Author       : Harshada Ugale
 * Description  : A Lexical Analyzer developed using C to read and
 *                analyze source code and identify different types
 *                of tokens such as keywords, identifiers, constants,
 *                operators, delimiters, and literals. It also
 *                validates number formats and detects unmatched
 *                brackets in the source code.
 */

#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"
#define MAX_LEN 100

// line & column 
extern int currentLine;
extern int currentCol;

//  keyword list 
extern char *keywords[32];

//  operator tables 
extern char op1[];
extern char *op2[];

//for brackets
extern int l_paren_brac,r_paren_brac;
extern int l_curly_brac,r_curly_brac;
extern int l_squ_brac,r_squ_brac;

// identifier 
int isKeywords(char buffer[]);
void handleKeywords(FILE *fp, char *buffer, char ch);

// digit
void handleDigit(FILE *fp, char *buffer, char ch);
void handleHex(FILE *fp, char *buffer, char prefix);
void handleOctal(FILE *fp, char *buffer, char prefix);
void handleBinary(FILE *fp, char *buffer, char prefix);
void handleDecimal(FILE *fp, char *buffer, char ch);

// string and char
void validStringLiteral(FILE *fp,char buffer[],char ch);
void validCharLiteral(FILE *fp,char buffer[],char ch);

//operators
int isOperator(char ch);
int isDualOperator(char buffer[]);
void handleOperator(FILE *fp,char buffer[],char ch);


//delimeters and brakets
void handleDelimiter(char ch);
void checkUnmatchedBrackets(void);

#endif