#ifndef RMCE_h
#define RMCE_h

#include "graph.h"

void bk_recursive(struct Graph &graph, vector<int> &R, vector<int> &P, vector<int> &X);
void rmce(struct Graph &graph);

#endif
