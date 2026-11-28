#ifndef GRAPH_ALGO_H
#define GRAPH_ALGO_H

#include "graph.h"

void bfs_traverse(struct Graph g, int source);
void dfs_traverse(struct Graph g, int source);
void shortest_distance(struct Graph g, int start);

#endif
