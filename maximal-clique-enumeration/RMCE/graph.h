#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <cstdint>

using namespace std;
enum SORT_MODE {DEGREE, DEGENERACY, INDEX};

struct vertex_weight{
	int v_id_;
	int v_weight_;
};

enum EdgeState : uint8_t{
	UNVISITED = 0,
	VISITED = 1, 
	DELETED = 2
};

struct Graph{
	int v_count_;
	int e_count_;
	vector<vector<int>> adj_list_;
	vector<vector<EdgeState>> edge_states_;
	vector<vector<float>> adj_list_weight_;
	vector<int> old_to_new; // for relabiling
	vector<int> new_to_old; // for relabiling
	vector<bool> globally_removed_vertices_;	 

	uint64_t maxclique_count = 0;

	Graph(){};
	Graph(string filename);
	void reorder(SORT_MODE mode = DEGREE);
};

#endif
