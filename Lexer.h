#ifndef LEXER_H
#define LEXER_H

#define MAX_STR_LEN 256

typedef enum {
    TOK_FN,
    TOK_IDENT,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACE,
    TOK_PRINT,
    TOK_PRINTLN,
    TOK_STR_LIT,
    TOK_SEMI,
    TOK_RETURN,
    TOK_INT_LIT,
    TOK_RBRACE,
    TOK_EOF
} TokenType;

typedef struct {
    TokenType type;
    int intVal;
    char text[MAX_STR_LEN];
    int line;
    int pos;
} Token;

const char *token_name(TokenType type);
void lex(char *file_name, Token **tokens, int *count, int *capacity, int lexdebug);

#endif