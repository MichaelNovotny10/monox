#include "Lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const char *token_name(TokenType type) {
    switch (type) {
        case TOK_FN:        return "TOK_FN";
        case TOK_IDENT:     return "TOK_IDENT";
        case TOK_LPAREN:    return "TOK_LPAREN";
        case TOK_RPAREN:    return "TOK_RPAREN";
        case TOK_LBRACE:    return "TOK_LBRACE";
        case TOK_PRINT:     return "TOK_PRINT";
        case TOK_PRINTLN:   return "TOK_PRINTLN";
        case TOK_STR_LIT:   return "TOK_STR_LIT";
        case TOK_SEMI:      return "TOK_SEMI";
        case TOK_RETURN:    return "TOK_RETURN";
        case TOK_INT_LIT:   return "TOK_INT_LIT";
        case TOK_RBRACE:    return "TOK_RBRACE";
        case TOK_EOF:       return "TOK_EOF";
        default:            return "TOK_UNKNOWN";
    }
}

static const char *token_literal(TokenType type) {
    switch (type) {
        case TOK_LPAREN: return "(";
        case TOK_RPAREN: return ")";
        case TOK_LBRACE: return "{";
        case TOK_RBRACE: return "}";
        case TOK_SEMI:   return ";";
        default:         return "";
    }
}

static void tok_push(Token **tokens, int *count, int *capacity, Token t) {
    if (*count >= *capacity) {
        *capacity *= 2;
        *tokens = realloc(*tokens, *capacity * sizeof(Token));
        if (!*tokens) { fprintf(stderr, "Out of memory\n"); exit(1); }
    }
    (*tokens)[(*count)++] = t;
}

Token make_simple_token(TokenType type, int line, int pos) {
    Token t;
    t.type = type;
    t.intVal = 0;
    t.text[0] = '\0';
    t.line = line;
    t.pos = pos;
    return t;
}

Token make_int_token(int val, int line, int pos) {
    Token t = make_simple_token(TOK_INT_LIT, line, pos);
    t.intVal = val;
    return t;
}

static TokenType keyword_type(const char *text) {
    if (strcmp(text, "fn")      == 0) return TOK_FN;
    if (strcmp(text, "print")   == 0) return TOK_PRINT;
    if (strcmp(text, "println") == 0) return TOK_PRINTLN;
    if (strcmp(text, "return")  == 0) return TOK_RETURN;
    return TOK_IDENT;
}

Token make_str_token(TokenType type, char text[], int line, int pos) {
    Token t = make_simple_token(type, line, pos);
    strcpy(t.text, text);
    return t;
}

void lex(char *file_name, Token **tokens, int *count, int *capacity, int lexdebug) {
    FILE* f = fopen(file_name, "r");

    if (f == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        exit(1);
    }

    int line = 1;
    int pos = 1;
    int c;

    while ((c = fgetc(f)) != EOF) {
        switch(c) {
            case '(': { tok_push(tokens, count, capacity, make_simple_token(TOK_LPAREN, line, pos)); pos++; break; }
            case ')': { tok_push(tokens, count, capacity, make_simple_token(TOK_RPAREN, line, pos)); pos++; break; }
            case '{': { tok_push(tokens, count, capacity, make_simple_token(TOK_LBRACE, line, pos)); pos++; break; }
            case '}': { tok_push(tokens, count, capacity, make_simple_token(TOK_RBRACE, line, pos)); pos++; break; }
            case ';': { tok_push(tokens, count, capacity, make_simple_token(TOK_SEMI,   line, pos)); pos++; break; }
            case ' ': { pos++; break; }
            case '\n':{ pos = 1; line++; break; }
            case '\t':{ pos++; break; }
            case '\r':{ pos++; break; }
        }
        if (isalpha(c)) {
            char text[MAX_STR_LEN];
            int len = 0;
            while (isalpha(c) && len < MAX_STR_LEN) {
                text[len++] = c;
                if (c == '\n') {
                    (line)++;
                    pos = 1;
                }
                else (pos)++;
                c = fgetc(f);
            }
            ungetc(c, f);
            text[len] = '\0';
            tok_push(tokens, count, capacity, make_str_token(keyword_type(text), text, line, pos));
        }
        else if (isdigit(c)) {
            int val = 0;
            while (isdigit(c)) {
                val = val * 10 + (c - '0');
                c = fgetc(f);
                pos++;
            }
            ungetc(c, f);
            tok_push(tokens, count, capacity, make_int_token(val, line, pos));
        }
        else if (c == '"') {
            char text[MAX_STR_LEN];
            int len = 0;
            while ((c = fgetc(f)) != '"' && c != EOF && len < MAX_STR_LEN - 1)
                text[len++] = c;
            text[len] = '\0';
            tok_push(tokens, count, capacity, make_str_token(TOK_STR_LIT, text, line, pos));
            pos += len + 2;
        }
        else if (c == '/') {
            if ((c = fgetc(f)) == '/') {
                while ((c = fgetc(f)) != '\n');
                line++;
                pos = 1;
            }
            else ungetc(c, f);
        }
    }
    tok_push(tokens, count, capacity, make_simple_token(TOK_EOF, line, pos));

    if (lexdebug) {
        for (int i = 0; i < *count; i++) {
            Token *t = &(*tokens)[i];
            const char *lit = token_literal(t->type);
            if (t->type == TOK_INT_LIT)
                printf("%-20s %d\n", token_name(t->type), t->intVal);
            else if (t->text[0] != '\0')
                printf("%-20s %s\n", token_name(t->type), t->text);
            else if (lit[0] != '\0')
                printf("%-20s %s\n", token_name(t->type), lit);
            else
                printf("%s\n", token_name(t->type));
        }
    }
}
