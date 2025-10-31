// The linkedList typedef

#ifndef LINK_NODE_H
#define LINK_NODE_H

#include "vector.h"

struct linkNode {
    vector node;
    struct linkNode* previous;
    struct linkNode* next;
}

typedef linkNode;

#endif