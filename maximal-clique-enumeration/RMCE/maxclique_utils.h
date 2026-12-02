#ifndef MAXCLIQUE_UTILS_H
#define MAXCLIQUE_UTILS_H
#include "graph.h"

void global_vertex_reduction(struct Graph &graph);
void global_edge_reduction(struct Graph &graph);
void report_max_clique(struct Graph &graph, vector<int> &mc);
void report_max_clique(struct Graph &graph, vector<int> &mc);
void report_max_2clique(struct Graph &graph, int v1, int v2);
void report_max_3clique(struct Graph &graph, int v1, int v2, int v3);
void trim_graph(struct Graph &graph);
void dynamic_reduction(vector<int> &R, vector<int> &P, vector<int> &X);
void get_right_neighborhood(const vector<int> &N, const int v, vector<int> &right_N);
void get_left_neighborhood(const vector<int> &N, const int v, vector<int> &left_N);

#endif
