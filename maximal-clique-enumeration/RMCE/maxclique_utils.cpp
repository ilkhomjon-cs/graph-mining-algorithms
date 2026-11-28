#include "maxclique_utils.h"
#include "graph.h"
#include "utils.h"

#include <cstdint>
#include <algorithm>
#include <queue>

using namespace std;

// Algorithm 3
void global_vertex_reduction(struct Graph &graph){
	queue<int> Q;
							 
	// enqueue all degree-two vertices to Q
	for(int v = 0; v < graph.v_count_; ++v){
		if(graph.adj_list_[v].size() <= 2)
			Q.push(v);
	}

	while(!Q.empty()){
		int v = Q.front();
		Q.pop();

		if(graph.globally_removed_vertices_[v] == true) 
			continue;
		// be CAREFUL about REMOVING vertices/edges during a DYNAMICALLY CHANGING vector
		// apply degree-two rule (Lemma 3)
		if(graph.adj_list_[v].size() == 2){
			int u = graph.adj_list_[v][0];
			int w = graph.adj_list_[v][1];

			// check whether u and w are adjacent vertices
			bool triangle = binary_search(graph.adj_list_[w].begin(), graph.adj_list_[w].end(), u);
			if(triangle == true)
				graph.maxclique_count++; // there is a triangle {v,u,w}
			else
				graph.maxclique_count += 2; // a couple of 2-cliques: {v,u} and {v,w}
							    
			// check whether N(u) and N(w) commonly contain v
			bool is_there_overlapping_vertices = false;

			// find intersection of N(u) and N(v)
			if(triangle == true){

				if(has_at_least_k_common_elements(graph.adj_list_[u], graph.adj_list_[w], 2) == true)
					is_there_overlapping_vertices = true;
				// N(u) and N(w) commonly contain ONLY v 
				// remove (u,w) and {u,w}
				if(triangle == true && is_there_overlapping_vertices == false){
					auto it = lower_bound(graph.adj_list_[u].begin(), graph.adj_list_[u].end(), w);
					graph.adj_list_[u].erase(it);
					it = lower_bound(graph.adj_list_[w].begin(), graph.adj_list_[w].end(), u);
					graph.adj_list_[w].erase(it);
				}

			}
			
			// remove (v,u)
			auto it = lower_bound(graph.adj_list_[u].begin(), graph.adj_list_[u].end(), v);
			graph.adj_list_[u].erase(it);
			// remove (v,w)
			it = lower_bound(graph.adj_list_[w].begin(), graph.adj_list_[w].end(), v);
			graph.adj_list_[w].erase(it);

			// remove {v}
			graph.adj_list_[v].clear();
			graph.globally_removed_vertices_[v] = true;

			// push new degree-two vertices if any
			if(graph.globally_removed_vertices_[u] == false && graph.adj_list_[u].size() <= 2)
				Q.push(u);
			if(graph.globally_removed_vertices_[w] == false && graph.adj_list_[w].size() <= 2)
				Q.push(w);
		}
		// apply degree-one rule (Lemma 3)
		else if(graph.adj_list_[v].size() == 1){
			int u = graph.adj_list_[v][0];
			// remove (v,u)
			auto it = lower_bound(graph.adj_list_[u].begin(), graph.adj_list_[u].end(), v);
			graph.adj_list_[u].erase(it);
			graph.maxclique_count++; 
			// remove {v}
			graph.adj_list_[v].clear();
			graph.globally_removed_vertices_[v] = true;
			// push new degree-two vertices if any
			if(graph.globally_removed_vertices_[u] == false && graph.adj_list_[u].size() <= 2)
				Q.push(u);
		}
	}
	// (physically) remove all vertices whose graph.globally_removed_vertices_ is false
	// for(int v = graph.v_count_ - 1; v >= 0; --v){
	// 	if(graph.globally_removed_vertices_[v] == true){
	// 		graph.adj_list_.erase(graph.adj_list_.begin() + v);
	// 	}
	// }

}

// Algorithm 4
void global_edge_reduction(struct Graph &graph){
	// initialize the edge_states for later marking
	for(int v = 0; v < graph.v_count_; ++v){
		if(graph.globally_removed_vertices_[v] == false)
			graph.edge_states_[v].resize(graph.adj_list_[v].size(), UNVISITED);
	}

	for(int v = 0; v < graph.v_count_; ++v){
		if(graph.globally_removed_vertices_[v] == true)
			continue;
		for(size_t neighbor_pos = 0; neighbor_pos < graph.adj_list_[v].size(); ++neighbor_pos){
			if(graph.edge_states_[v][neighbor_pos] == UNVISITED){
				int n_v = graph.adj_list_[v][neighbor_pos];
				int first_common_neighbor = find_kth_common_element(graph.adj_list_[v], graph.adj_list_[n_v], 1);
				// remove the edge (v, n_v) if no common neighbor exists in N(v) and N(n_v)
				if(first_common_neighbor < 0){
					graph.edge_states_[v][neighbor_pos] = DELETED;
					size_t pos = find_neighbor_pos(graph.adj_list_[n_v], v);
					graph.edge_states_[n_v][pos] = DELETED;
					graph.maxclique_count++;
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
