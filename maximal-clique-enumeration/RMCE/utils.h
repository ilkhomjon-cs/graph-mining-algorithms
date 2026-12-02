#ifndef UTILS_H
#define UTILS_H

#include "graph.h"

void print_graph(struct Graph &g);
void print_adj_list(struct Graph &g);
bool has_at_least_k_common_elements(const vector<int> &a, const vector<int> &b, int k);
bool has_at_least_k_existing_common_elements(const struct Graph &graph, int a, int b, int k);
int find_kth_common_element(const vector<int> &a, const vector<int> &b, int k);
int find_kth_existing_common_element(const Graph &graph, int a, int b, int k);
int count_intersecting_elements_merge_based(const vector<int> &a, const vector<int> &b);
int count_intersecting_elements_within_range(const vector<int> &a, const vector<int> &b, int starting_pos);
size_t find_neighbor_pos(const vector<int>&neighbor, int v);
void print_maxclique_count(const struct Graph &graph);
void set_difference_merge_based(const vector<int>&a, const vector<int> &b, vector<int> &diff_set);
void set_intersection_merge_based(const vector<int> &a, const vector<int> &b, vector<int> &intersect_set);
void set_union_merge_based(const vector<int> &a, const vector<int> &b, vector<int> &union_set);
bool is_subset(const vector<int> subset, const vector<int> set);

#endif
