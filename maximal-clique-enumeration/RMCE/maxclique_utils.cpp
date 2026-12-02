#include "maxclique_utils.h"
#include "graph.h"
#include "utils.h"

#include <cstdint>
#include <algorithm>
#include <queue>

using namespace std;

// Algorithm 4
void global_edge_reduction(struct Graph &graph){
	for(size_t v = 0; v < graph.adj_list_.size(); ++v){
		if(graph.globally_removed_vertices_[v] == true)
			continue;
		for(size_t neighbor_pos = 0; neighbor_pos < graph.adj_list_[v].size(); ++neighbor_pos){
			if(graph.edge_states_[v][neighbor_pos] == UNVISITED){
				int n_v = graph.adj_list_[v][neighbor_pos];
				int first_common_neighbor = find_kth_existing_common_element(graph, v, n_v, 1);
				// remove the edge (v, n_v) if no common neighbor exists in N(v) and N(n_v)
				if(first_common_neighbor < 0){
					graph.edge_states_[v][neighbor_pos] = DELETED;
					graph.degrees_[v]--;
					size_t pos = find_neighbor_pos(graph.adj_list_[n_v], v);
					graph.edge_states_[n_v][pos] = DELETED;
					graph.degrees_[n_v]--;
					graph.maxclique_count_++;
					if(graph.output_mode_ == STORE || graph.output_mode_ == PRINT)
						report_max_2clique(graph, v, n_v);
				}
				else{
					// mark (v, n_v)
					graph.edge_states_[v][neighbor_pos] = VISITED;
					size_t pos = find_neighbor_pos(graph.adj_list_[n_v], v);
					graph.edge_states_[n_v][pos] = VISITED;

					// mark (v, common_neighbor)
					pos = find_neighbor_pos(graph.adj_list_[v], first_common_neighbor);
					graph.edge_states_[v][pos] = VISITED;
					pos = find_neighbor_pos(graph.adj_list_[first_common_neighbor], v);
					graph.edge_states_[first_common_neighbor][pos] = VISITED;

					// mark (n_v, common_neighbor)
					pos = find_neighbor_pos(graph.adj_list_[n_v], first_common_neighbor);
					graph.edge_states_[n_v][pos] = VISITED;
					pos = find_neighbor_pos(graph.adj_list_[first_common_neighbor], n_v);
					graph.edge_states_[first_common_neighbor][pos] = VISITED;
				}
			}	
		}
	}
}

// Algorithm 3
void global_vertex_reduction(struct Graph &graph){
	queue<int> Q;
	int vertex_pos = 0;
							 
	// enqueue all degree-two vertices to Q
	for(size_t v = 0; v < graph.adj_list_.size(); ++v){
		if(graph.degrees_[v] <= 2)
			Q.push(v);
	}

	while(!Q.empty()){
		int v = Q.front();
		Q.pop();

		if(graph.globally_removed_vertices_[v] == true) 
			continue;
		// apply degree-two rule (Lemma 3)
		if(graph.degrees_[v] == 2){
			int degree_value = 0;
			size_t v_id = 0;
			int two_neighbors[2];
			int two_neighbors_pos[2];
			
			while(degree_value != 2 && v_id < graph.adj_list_[v].size()){
				if(graph.edge_states_[v][v_id] == DELETED){
					continue;
					++v_id;	
				}
				two_neighbors[degree_value] = graph.adj_list_[v][v_id];
				two_neighbors_pos[degree_value] = v_id;
				++v_id;
				++degree_value;
			}

			int u = two_neighbors[0], u_pos = two_neighbors_pos[0];
			int w = two_neighbors[1], w_pos = two_neighbors_pos[1];


			// check whether u and w are adjacent vertices
			vertex_pos = find_neighbor_pos(graph.adj_list_[w], u);
			bool triangle = graph.edge_states_[w][vertex_pos] != DELETED && binary_search(graph.adj_list_[w].begin(), graph.adj_list_[w].end(), u);
			if(triangle == true){
				graph.maxclique_count_++; // there is a triangle {v,u,w}
				if(graph.output_mode_ == STORE || graph.output_mode_ == PRINT){
					report_max_3clique(graph, v, u, w);
				}
			}
			else{
				graph.maxclique_count_ += 2; // a couple of 2-cliques: {v,u} and {v,w}
				if(graph.output_mode_ == STORE || graph.output_mode_ == PRINT){
					report_max_2clique(graph, v, u);
				}
			}
							    
			// check whether N(u) and N(w) commonly contain v
			bool is_there_overlapping_vertices = false;

			if(triangle == true){
				// find intersection of N(u) and N(v)
				if(has_at_least_k_existing_common_elements(graph, u, w, 2) == true)
					is_there_overlapping_vertices = true;

				// N(u) and N(w) commonly contain ONLY v 
				if(triangle == true && is_there_overlapping_vertices == false){
					// remove (u,w) 
					vertex_pos = find_neighbor_pos(graph.adj_list_[u], w);
					graph.edge_states_[u][vertex_pos] = DELETED;
					graph.degrees_[u]--;

					vertex_pos = find_neighbor_pos(graph.adj_list_[w], u);
					graph.edge_states_[w][vertex_pos] = DELETED;
					graph.degrees_[w]--;
				}

			}
			
			// remove (u,v)
			vertex_pos = find_neighbor_pos(graph.adj_list_[u], v);
			graph.edge_states_[u][vertex_pos] = DELETED;
			graph.degrees_[u]--;
			// remove (w,v)
			vertex_pos = find_neighbor_pos(graph.adj_list_[w], v);
			graph.edge_states_[w][vertex_pos] = DELETED;
			graph.degrees_[w]--;
			// remove {v}
			graph.edge_states_[v][u_pos] = graph.edge_states_[v][w_pos] = DELETED;
			graph.degrees_[v] = 0;
			graph.globally_removed_vertices_[v] = true;
			--graph.v_count_;

			// push new degree-two vertices if any
			if(graph.globally_removed_vertices_[u] == false && graph.degrees_[u] <= 2)
				Q.push(u);
			if(graph.globally_removed_vertices_[w] == false && graph.degrees_[w] <= 2)
				Q.push(w);
		}
		// apply degree-one rule (Lemma 3)
		else if(graph.degrees_[v] == 1){
			int u, u_pos = 0;

			while(graph.edge_states_[v][u_pos] != DELETED){
				++u_pos;
			}

			u = graph.adj_list_[v][u_pos];
			// remove (v,u)
			vertex_pos = find_neighbor_pos(graph.adj_list_[u], v);
			graph.edge_states_[u][vertex_pos] = DELETED;
			graph.degrees_[u]--;
			graph.maxclique_count_++; 
			if(graph.output_mode_ == STORE || graph.output_mode_ == PRINT)
				report_max_2clique(graph, v, u);
			// remove {v}
			graph.edge_states_[v][u_pos] = DELETED;
			graph.degrees_[v] = 0;
			graph.globally_removed_vertices_[v] = true;
			--graph.v_count_;
			// push new degree-two vertex if possible
			if(graph.globally_removed_vertices_[u] == false && graph.degrees_[u] <= 2)
				Q.push(u);
		}
		else if(graph.degrees_[v] == 0){
			graph.globally_removed_vertices_[v] = true;
			--graph.v_count_;
		}
	}
	// (physically) remove all vertices whose graph.globally_removed_vertices_ is false
	// for(int v = graph.adj_list_.size()- 1; v >= 0; --v){
	// 	if(graph.globally_removed_vertices_[v] == true){
	// 		graph.adj_list_.erase(graph.adj_list_.begin() + v);
	// 	}
	// }

}

// stores a new maximal clique
void report_max_clique(struct Graph &graph, vector<int> &mc){
	int vertex;

	for(size_t i = 0; i < mc.size(); ++i){
		vertex = graph.new_to_old_[mc[i]];
		graph.max_clique_vertices_.push_back(vertex);
	}

	graph.max_clique_offsets_.push_back(graph.max_clique_vertices_.size());
}

// stores a new maximal 2-clique
void report_max_2clique(struct Graph &graph, int v1, int v2){
	graph.max_clique_vertices_.push_back(v1);
	graph.max_clique_vertices_.push_back(v2);
	graph.max_clique_offsets_.push_back(graph.max_clique_vertices_.size());
}

// stores a new maximal 3-clique (triangle)
void report_max_3clique(struct Graph &graph, int v1, int v2, int v3){
	graph.max_clique_vertices_.push_back(v1);
	graph.max_clique_vertices_.push_back(v2);
	graph.max_clique_vertices_.push_back(v3);
	graph.max_clique_offsets_.push_back(graph.max_clique_vertices_.size());
}

// physically remove all deteled vertices and edges after the global reductions
// this function trims based on graph.globally_removed_vertices_ and graph.edge_states_ 
void trim_graph(struct Graph &graph){
	// new graph construction 
	vector<vector<int>> new_adj_list;
	vector<int> new_to_old;
	vector<int> old_to_new(graph.adj_list_.size(), -1);
	int new_v_count = 0;
	int new_e_count = 0;

	// construct new vertex set excluding deleted vertices
	for(size_t v = 0; v < graph.adj_list_.size(); ++v){
		if(graph.globally_removed_vertices_[v] == false){
			new_to_old.push_back(v);
			old_to_new[v] = new_v_count;
			new_v_count++;
		}
	}

	new_adj_list.resize(new_to_old.size());
	
	// construct new adjacency lists excluding deleted edges  
	int vertex_id;
	for(size_t v = 0; v < graph.adj_list_.size(); ++v){
		if(graph.globally_removed_vertices_[v] == true)
			continue;
		for(size_t neighbor_pos = 0; neighbor_pos < graph.adj_list_[v].size(); ++neighbor_pos){
			if(graph.edge_states_[v][neighbor_pos] == DELETED)
				continue;
			vertex_id = graph.adj_list_[v][neighbor_pos];
			new_adj_list[old_to_new[v]].push_back(old_to_new[vertex_id]);
			++new_e_count;
		}
	}
	graph.v_count_ = new_v_count;
	graph.e_count_ = new_e_count / 2;
	graph.adj_list_ = move(new_adj_list);
	graph.new_to_old_ = move(new_to_old);
	graph.old_to_new_ = move(old_to_new); // this array contains -1 values

	// keep these if you want some statistics about the trimming
	// graph.edge_states_.clear();
	// graph.globally_removed_vertices_.clear();
}

void dynamic_reduction(vector<int> &R, vector<int> &P, vector<int> &X){

}

// neighbors of v which are located after v in degeneracy order
void get_right_neighborhood(const vector<int> &N, const int v, vector<int> &right_N){
	auto it = upper_bound(N.begin(), N.end(), v);
	right_N.assign(it, N.end());
}


// neighbors of v which are located after v in degeneracy order
void get_left_neighborhood(const vector<int> &N, const int v, vector<int> &left_N){
	auto it = lower_bound(N.begin(), N.end(), v);
	left_N.assign(N.begin(), it);
}

