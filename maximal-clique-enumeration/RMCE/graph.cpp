#include <fstream>
#include <iostream>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <climits>

#include "graph.h"

using namespace std;

Graph::Graph(string filename, OUTPUT_MODE output_mode){
	ifstream file(filename);

	file >> initial_v_count_ >> initial_e_count_;
	v_count_ = initial_v_count_;
	e_count_ = initial_e_count_;
	adj_list_.resize(v_count_);
	edge_states_.resize(v_count_);
	adj_list_weight_.resize(v_count_);
	int u, v;

	for(int i = 0; i < e_count_; ++i){
		file >> u >> v;

		adj_list_[u].push_back(v);
		adj_list_[v].push_back(u);
	}

	// remove duplicate edges
	for (int v = 0; v < v_count_; ++v) {
	    auto& neighbors = adj_list_[v];
	
	    sort(neighbors.begin(), neighbors.end());
	
	    neighbors.erase(
	        unique(neighbors.begin(), neighbors.end()),
	        neighbors.end()
	    );
	}

	// re-count the edge number 
	int new_e_count = 0;

	for (int v = 0; v < v_count_; ++v) 
		new_e_count += adj_list_[v].size();

	if(initial_e_count_ != new_e_count / 2)
		cout << "Dataset contains duplicate edges" << endl;

	initial_e_count_ = e_count_ = new_e_count / 2;

	globally_removed_vertices_.resize(v_count_, false);	 
	old_to_new_.resize(v_count_);
	new_to_old_.resize(v_count_);
	degrees_.resize(v_count_);

	for(int i = 0; i < v_count_; ++i){
		degrees_[i] = adj_list_[i].size();
		edge_states_[i].resize(degrees_[i], UNVISITED);
	}

	iota(old_to_new_.begin(), old_to_new_.end(), 0);
	iota(new_to_old_.begin(), new_to_old_.end(), 0);

	output_mode_ = output_mode; 

	// sorting adjacent lists
	for(int i = 0; i < v_count_; ++i){
		sort(adj_list_[i].begin(), adj_list_[i].end());
	}

	file.close();
}

void Graph::reorder(SORT_MODE mode){
	int n = v_count_;

	if(mode == DEGREE){
		vector<int> pos(n);
		vector<int> new_to_original(n);
		iota(new_to_original.begin(), new_to_original.end(), 0);

		sort(new_to_original.begin(), new_to_original.end(),
			[&](int a, int b){
				return adj_list_[a].size() > adj_list_[b].size();
			}	
		);

		int new_v = 0;
		for(int i = 0; i < n; ++i){
			new_v = new_to_original[i];
			pos[new_v] = i;
			new_to_original[i] = new_to_old_[new_v];
		}

		new_to_old_ = move(new_to_original);
		
		for(int i = 0; i < n; ++i){
			old_to_new_[new_to_old_[i]] = i;
		}

		vector<vector<int>> new_adj_list(n);

		for(int i = 0; i < n; ++i){
			int new_u = pos[i];

			for(int j : adj_list_[i]){
				int new_v = pos[j];
				new_adj_list[new_u].push_back(new_v);
			}	
		}

		adj_list_ = move(new_adj_list);

		// sort adjacent vertices by index values
		for(int i = 0; i < n; ++i){
			sort(adj_list_[i].begin(), adj_list_[i].end());
		}
	}
	else if(mode == DEGENERACY){
		vector<int> degrees(n);
		vector<int> degree_dist;
		vector<int> vert(n, -1);
		vector<int> pos(n);
		vector<int> bin;
		vector<int> new_to_original(n);

		int max_deg = 0, deg, boundry = 0, current_pos;

		for(int i = 0; i < n; ++i){
			deg = adj_list_[i].size();
			if(deg > max_deg){
				max_deg = deg;
			}
		}

		// bucket construction
		bin.resize(max_deg + 1);
		degree_dist.resize(max_deg + 1, 0);

		for(int i = 0; i < n; ++i){
			deg = adj_list_[i].size();
			degrees[i] = deg;
			degree_dist[deg]++;
		}

		for(int i = 0; i < max_deg + 1; ++i){
			bin[i] = boundry;
			boundry += degree_dist[i];
		}

		for(int i = 0; i < n; ++i){
			deg = adj_list_[i].size();
			current_pos = bin[deg] + --degree_dist[deg];
			vert[current_pos] = i;	
			pos[i] = current_pos;
		}

		// decomposition
		int lower_boundry_pos, lower_boundry_id, neighbor_pos, neighbor_deg;

		// use when you need the degenracy value of a vertex
		// vector <int> degeneracy_value(n, 0);

		for(int i = 0; i < v_count_; ++i){
			int peeled_ver_id = vert[i];	// a vertex w
			// two-layer relabeling (degeneracy-> graph trimming -> original graph)ith the lowest degree
			new_to_original[i] = new_to_old_[peeled_ver_id];

			// use when you need the degenracy value of a vertex
			// degeneracy_value[peeled_ver_id] = degrees[peeled_ver_id];

			// update degrees of adjacent vertices
			for(auto neighbor : adj_list_[peeled_ver_id]){
				if(degrees[peeled_ver_id] < degrees[neighbor]){
					neighbor_pos = pos[neighbor];	
					neighbor_deg = degrees[neighbor];
					lower_boundry_pos = bin[neighbor_deg];
					lower_boundry_id = vert[lower_boundry_pos];
					// swap the positions of the updated vertex
					if(neighbor != lower_boundry_id){
						swap(vert[lower_boundry_pos], vert[neighbor_pos]); 
						swap(pos[lower_boundry_id], pos[neighbor]); 
					}
					bin[neighbor_deg]++; 	// shift the current lowest boundry
					degrees[neighbor]--; // updated degree of a neighbor of peeled vertex
				}
			}
		}
		
		// relabeling vertex ids 
		for(int i = 0; i < n; ++i){
			old_to_new_[new_to_original[i]] = i;
		}

		new_to_old_ = move(new_to_original);

		// new adjacency list construction
		vector<vector<int>> new_adj_list(n);
		degrees_.resize(n);

		for(int i = 0; i < n; ++i){
			int new_u = pos[i];

			for(int j : adj_list_[i]){
				int new_v = pos[j];
				new_adj_list[new_u].push_back(new_v);
			}	

			// make global degree vector consistent 
			degrees_[new_u] = new_adj_list[new_u].size();
		}

		adj_list_ = move(new_adj_list);

		// sort adjacent vertices by index values
		for(int i = 0; i < n; ++i){
			sort(adj_list_[i].begin(), adj_list_[i].end());
		}
	}
}

