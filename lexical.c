#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "lexical.h"

FILE *fp;

static const char* keywords[MAX_KEYWORDS] = {
    "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"
};

static const char* operators = "+-*/%=!<>|&";
static const char* specialCharacters = ",;{}()[]";

// Initialize file
void initializeLexer(const char* filename)
{
    fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Error opening file\n");
        exit(1);
    }
}

// Check keyword
int isKeyword(const char* str)
{
    for(int i = 0; i < MAX_KEYWORDS; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// Check operator
int isOperator(const char* str)
{
    return (strlen(str) == 1 && strchr(operators, str[0]));
}

// Check special character
int isSpecialCharacter(char ch)
{
    return strchr(specialCharacters, ch) != NULL;
}

// Check constant (only integers for simplicity)
int isConstant(const char* str)
{
    for(int i = 0; str[i]; i++)
    {
        if(!isdigit(str[i]))
            return 0;
    }
    return 1;
}

// Check identifier
int isIdentifier(const char* str)
{
    if(!isalpha(str[0]) && str[0] != '_')
        return 0;

    for(int i = 1; str[i]; i++)
    {
        if(!isalnum(str[i]) && str[i] != '_')
            return 0;
    }
    return 1;
}

// Categorize token
void categorizeToken(Token* token)
{
    if(isKeyword(token->lexeme))
        token->type = KEYWORD;
    else if(isOperator(token->lexeme))
        token->type = OPERATOR;
    else if(strlen(token->lexeme) == 1 && isSpecialCharacter(token->lexeme[0]))
        token->type = SPECIAL_CHARACTER;
    else if(isConstant(token->lexeme))
        token->type = CONSTANT;
    else if(isIdentifier(token->lexeme))
        token->type = IDENTIFIER;
    else
        token->type = UNKNOWN;
}

// Get next token
Token getNextToken()
{
    Token token;
    char ch;
    int i = 0;

    token.lexeme[0] = '\0';
    token.type = UNKNOWN;

    // Skip whitespace
    while((ch = fgetc(fp)) != EOF && isspace(ch));

    if(ch == EOF)
        return token;

    // Identifier or keyword
    if(isalpha(ch) || ch == '_')
    {
        token.lexeme[i++] = ch;

        while((ch = fgetc(fp)), isalnum(ch) || ch == '_')
            token.lexeme[i++] = ch;

        token.lexeme[i] = '\0';
        fseek(fp, -1, SEEK_CUR);
    }
    // Number
    else if(isdigit(ch))
    {
        token.lexeme[i++] = ch;

        while((ch = fgetc(fp)), isdigit(ch))
            token.lexeme[i++] = ch;

        token.lexeme[i] = '\0';
        fseek(fp, -1, SEEK_CUR);
    }
    // Operator / special character
    else
    {
        token.lexeme[0] = ch;
        token.lexeme[1] = '\0';
    }

    categorizeToken(&token);
    return token;
}