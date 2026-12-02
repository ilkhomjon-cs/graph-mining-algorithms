#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <cstdint>

using namespace std;
enum SORT_MODE {DEGREE, DEGENERACY, INDEX};
enum OUTPUT_MODE {COUNT, STORE, WRITE_TO_FILE, PRINT};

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
	int initial_v_count_;
	int v_count_;
	int initial_e_count_;
	int e_count_;

	vector<vector<int>> adj_list_;
	vector<vector<EdgeState>> edge_states_;
	vector<vector<float>> adj_list_weight_;
	vector<int> old_to_new_; // for relabiling
	vector<int> new_to_old_; // for relabiling
	vector<bool> globally_removed_vertices_;	 
	vector<int> degrees_;

	uint64_t maxclique_count_ = 0;
	vector<int> max_clique_vertices_;
	vector<size_t> max_clique_offsets_;

	OUTPUT_MODE output_mode_;

	Graph(){};
	Graph(string filename, OUTPUT_MODE output_mode = COUNT);
	void reorder(SORT_MODE mode = DEGREE);
};

#endif
