#include <fstream>
#include <iostream>
#include <algorithm>
#include <numeric>
#include <cstdint>
#include <climits>

#include "graph.h"

using namespace std;

Graph::Graph(string filename){
	ifstream file(filename);

	file >> v_count_ >> e_count_;
	adj_list_.resize(v_count_);
	edge_states_.resize(v_count_);
	adj_list_weight_.resize(v_count_);
	int u, v;

	for(int i = 0; i < e_count_; ++i){
		file >> u >> v;

		adj_list_[u].push_back(v);
		adj_list_[v].push_back(u);
	}

	globally_removed_vertices_.resize(v_count_, false);	 
	old_to_new.resize(v_count_);
	new_to_old.resize(v_count_);

	iota(old_to_new.begin(), old_to_new.end(), 0);
	iota(new_to_old.begin(), new_to_old.end(), 0);

	file.close();
}

void Graph::reorder(SORT_MODE mode){
	uint64_t n = v_count_;

	if(mode == DEGREE){
		sort(new_to_old.begin(), new_to_old.end(),
			[&](int a, int b){
				return adj_list_[a].size() > adj_list_[b].size();
			}	
		);
		
		for(uint64_t i = 0; i < n; ++i){
			old_to_new[new_to_old[i]] = i;
		}

		vector<vector<int>> new_adj_list(n);

		for(uint64_t i = 0; i < n; ++i){
			int new_u = old_to_new[i];
			for(int j : adj_list_[i]){
				int new_v = old_to_new[j];
				new_adj_list[new_u].push_back(new_v);
			}	
		}

		adj_list_ = move(new_adj_list);

		// sort adjacent vertices by index values
		for(uint64_t i = 0; i < n; ++i){
			sort(adj_list_[i].begin(), adj_list_[i].end());
		}
	}
	else if(mode == DEGENERACY){
		vector<int> degrees(n);
		vector<int> degree_dist;
		vector<int> vert(n, -1);
		vector<int> pos(n);
		vector<int> bin;
			
		int max_deg = 0, d;
		for(uint64_t i = 0; i < n; ++i){
			d = adj_list_[i].size();
			if(d > max_deg){
				max_deg = d;
			}
		}

		// bucket construction
		bin.resize(max_deg + 1);
		degree_dist.resize(max_deg + 1, 0);

		for(uint64_t i = 0; i < n; ++i){
			d = adj_list_[i].size();
			degree_dist[d]++;
			degrees[i] = d;
		}

		int boundry = 0;
		for(int i = 0; i < max_deg + 1; ++i){
			bin[i] = boundry;
			boundry += degree_dist[i];
		}

		int deg, current_pos;
		for(uint64_t i = 0; i < n; ++i){
			deg = adj_list_[i].size();
			current_pos = bin[deg] + --degree_dist[deg];
			vert[current_pos] = i;	
			pos[i] = current_pos;
		}

		// decomposition
		int lower_boundry_pos, lower_boundry_id, neighbor_pos, neighbor_deg;
		vector <int> degeneracy_value(n, 0);
		for(int i = 0; i < v_count_; ++i){
			int peeled_ver_id  = vert[i];	// a vertex with the lowest degree
			new_to_old[i] = peeled_ver_id;
			degeneracy_value[peeled_ver_id] = degrees[peeled_ver_id];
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

		for(uint64_t i = 0; i < n; ++i){
			old_to_new[new_to_old[i]] = i;
		}

		vector<vector<int>> new_adj_list(n);

		for(uint64_t i = 0; i < n; ++i){
			int new_u = old_to_new[i];
			for(int j : adj_list_[i]){
				int new_v = old_to_new[j];
				new_adj_list[new_u].push_back(new_v);
			}	
		}

		adj_list_ = move(new_adj_list);

		// sort adjacent vertices by index values
		for(uint64_t i = 0; i < n; ++i){
			sort(adj_list_[i].begin(), adj_list_[i].end());
		}
	}
}
