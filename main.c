#include <stdio.h>
#include "lexical.h"

int main(int argc, char *argv[])
{
    if(argc < 2)
    {
        printf("Usage: ./lexer <filename>\n");
        return 1;
    }

    initializeLexer(argv[1]);

    Token token;

    while (1)
    {
        token = getNextToken();

        if(token.type == UNKNOWN && token.lexeme[0] == '\0')
            break;

        printf("Token: %-10s Type: %d\n", token.lexeme, token.type);
    }

    return 0;
}