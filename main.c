#include "Lexer.h"
#include "Parser.h"
#include "Interpreter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INITIAL_CAPACITY 256



static int parse_args(int argc, char *argv[], int *lexdebug, int *parsedebug) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Error: Expected 1-2 arguments, got %d\n", argc - 1);
        return 1;
    }
    if (argc == 3) {
        if (strcmp(argv[2], "--debug") == 0) {
            *lexdebug = 1;
            *parsedebug = 1;
        } 
        else if (strcmp(argv[2], "--lexdebug") == 0) {
            *lexdebug = 1;
        } 
        else if (strcmp(argv[2], "--parsedebug") == 0) {
            *parsedebug = 1;
        } 
        else {
            fprintf(stderr, "Error: Unknown flag '%s'\n", argv[2]);
            return 1;
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    int lexdebug = 0;
    int parsedebug = 0;

    if (parse_args(argc, argv, &lexdebug, &parsedebug) != 0)
        return 1;

    int tok_cap  = INITIAL_CAPACITY;
    int node_cap = INITIAL_CAPACITY;
    Token *tokens = malloc(tok_cap  * sizeof(Token));
    Node  *nodes  = malloc(node_cap * sizeof(Node));
    int count      = 0;
    int node_count = 0;

    lex(argv[1], &tokens, &count, &tok_cap, lexdebug);
    if (lexdebug) printf("\n");
    parse(tokens, count, &nodes, &node_count, &node_cap, parsedebug);
    if (parsedebug) printf("\n");
    interpret(nodes, node_count);

    free(tokens);
    free(nodes);
    return 0;
}