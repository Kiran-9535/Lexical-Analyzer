#ifndef LEXER_H
#define LEXER_H

#define MAX_KEYWORDS 20
#define MAX_TOKEN_SIZE 100

// Token types
typedef enum {
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    CONSTANT,
    IDENTIFIER,
    UNKNOWN
} TokenType;

// Token structure
typedef struct {
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

// Function declarations
void initializeLexer(const char* filename);
Token getNextToken();
void categorizeToken(Token* token);

// Helper functions
int isKeyword(const char* str);
int isOperator(const char* str);
int isSpecialCharacter(char ch);
int isConstant(const char* str);
int isIdentifier(const char* str);

#endif