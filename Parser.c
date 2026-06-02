#include "Parser.h"
#include "Lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *node_name(NodeType type) {
    switch (type) {
        case NODE_FN:      return "NODE_FN";
        case NODE_PRINT:   return "NODE_PRINT";
        case NODE_PRINTLN: return "NODE_PRINTLN";
        case NODE_RETURN:  return "NODE_RETURN";
        default:           return "NODE_UNKNOWN";
    }
}

static Token peek(Token *tokens, int pos) {
    return tokens[pos];
}

static Token expect(Token *tokens, int *pos, TokenType expected) {
    Token t = tokens[*pos];
    if (t.type != expected) {
        fprintf(stderr, "Error: Expected %s, got %s at %d:%d\n",
            token_name(expected), token_name(t.type), t.line, t.pos);
        exit(1);
    }
    (*pos)++;
    return t;
}

static Node parse_println(Token *tokens, int *pos) {
    expect(tokens, pos, TOK_PRINTLN);
    expect(tokens, pos, TOK_LPAREN);
    Token str = expect(tokens, pos, TOK_STR_LIT);
    expect(tokens, pos, TOK_RPAREN);
    expect(tokens, pos, TOK_SEMI);

    Node n;
    n.type = NODE_PRINTLN;
    n.intVal = 0;
    strcpy(n.text, str.text);
    return n;
}

static Node parse_print(Token *tokens, int *pos) {
    expect(tokens, pos, TOK_PRINT);
    expect(tokens, pos, TOK_LPAREN);
    Token str = expect(tokens, pos, TOK_STR_LIT);
    expect(tokens, pos, TOK_RPAREN);
    expect(tokens, pos, TOK_SEMI);

    Node n;
    n.type = NODE_PRINT;
    n.intVal = 0;
    strcpy(n.text, str.text);
    return n;
}

static Node parse_return(Token *tokens, int *pos) {
    expect(tokens, pos, TOK_RETURN);
    Token val = expect(tokens, pos, TOK_INT_LIT);
    expect(tokens, pos, TOK_SEMI);

    Node n;
    n.type = NODE_RETURN;
    n.intVal = val.intVal;
    n.text[0] = '\0';
    return n;
}

static void node_push(Node **nodes, int *node_count, int *capacity, Node n) {
    if (*node_count >= *capacity) {
        *capacity *= 2;
        *nodes = realloc(*nodes, *capacity * sizeof(Node));
        if (!*nodes) { fprintf(stderr, "Out of memory\n"); exit(1); }
    }
    (*nodes)[(*node_count)++] = n;
}

static void parse_fn(Token *tokens, int *pos, Node **nodes, int *node_count, int *capacity) {
    expect(tokens, pos, TOK_FN);
    Token name = expect(tokens, pos, TOK_IDENT);
    expect(tokens, pos, TOK_LPAREN);
    expect(tokens, pos, TOK_RPAREN);
    expect(tokens, pos, TOK_LBRACE);

    Node fn;
    fn.type = NODE_FN;
    fn.intVal = 0;
    strcpy(fn.text, name.text);
    node_push(nodes, node_count, capacity, fn);

    while (peek(tokens, *pos).type != TOK_RBRACE && peek(tokens, *pos).type != TOK_EOF) {
        TokenType next = peek(tokens, *pos).type;
        if (next == TOK_PRINTLN)
            node_push(nodes, node_count, capacity, parse_println(tokens, pos));
        else if (next == TOK_PRINT)
            node_push(nodes, node_count, capacity, parse_print(tokens, pos));
        else if (next == TOK_RETURN)
            node_push(nodes, node_count, capacity, parse_return(tokens, pos));
        else {
            fprintf(stderr, "Error: Unexpected token %s at %d:%d\n",
                token_name(next), tokens[*pos].line, tokens[*pos].pos);
            exit(1);
        }
    }

    expect(tokens, pos, TOK_RBRACE);
}

void parse(Token *tokens, int count, Node **nodes, int *node_count, int *capacity, int parsedebug) {
    int pos = 0;

    while (tokens[pos].type != TOK_EOF) {
        if (tokens[pos].type == TOK_FN)
            parse_fn(tokens, &pos, nodes, node_count, capacity);
        else {
            fprintf(stderr, "Error: Unexpected token %s at top level\n",
                token_name(tokens[pos].type));
            exit(1);
        }
    }

    if (parsedebug) {
        for (int i = 0; i < *node_count; i++) {
            Node *n = &(*nodes)[i];
            if (n->type == NODE_RETURN)
                printf("%-20s %d\n", node_name(n->type), n->intVal);
            else if (n->text[0] != '\0')
                printf("%-20s %s\n", node_name(n->type), n->text);
            else
                printf("%s\n", node_name(n->type));
        }
    }
}
