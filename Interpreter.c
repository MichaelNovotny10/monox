#include "Interpreter.h"
#include <stdio.h>
#include <stdlib.h>

void interpret(Node *nodes, int node_count) {
    for (int i = 0; i < node_count; i++) {
        Node *n = &nodes[i];
        switch (n->type) {
            case NODE_FN:      break;
            case NODE_PRINTLN: printf("%s\n", (*n).text); break;
            case NODE_PRINT:   printf("%s",   (*n).text); break;
            case NODE_RETURN:  exit((*n).intVal);
        }
    }
}
