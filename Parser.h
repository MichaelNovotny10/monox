#ifndef PARSER_H
#define PARSER_H

#include "Lexer.h"


typedef enum {
    NODE_FN,
    NODE_PRINT,
    NODE_PRINTLN,
    NODE_RETURN
} NodeType;

typedef struct {
    NodeType type;
    int intVal;
    char text[MAX_STR_LEN];
} Node;

const char *node_name(NodeType type);
void parse(Token *tokens, int count, Node **nodes, int *node_count, int *capacity, int parsedebug);

#endif
