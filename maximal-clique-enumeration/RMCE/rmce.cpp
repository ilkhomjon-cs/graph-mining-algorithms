#include <numeric>

#include "rmce.h"
#include "maxclique_utils.h"
#include "utils.h"

using namespace std;

void bk_recursive(struct Graph &graph, vector<int> &R, vector<int> &P, vector<int> &X){
	// base cases
	if (P.empty() && X.empty()){
		++graph.maxclique_count_;

		if(graph.output_mode_ == STORE || graph.output_mode_ == PRINT){
			report_max_clique(graph, R);
		}
		return;
	}

	if(P.empty())
		return;

	// apply dynamic reduction 
	// dynamic_reduction(R, P, X);

	// choose a pivot
	// choose a vertex u from X union P that has the most neighbors in P

	int pivot_u = -1;
	int max_neighbor_cnt = -1, cnt;
	vector<int> p_union_x;

	set_union_merge_based(P, X, p_union_x);

	// scan vertices from P U X for choosing a pivot
	for(int pivot_candidate : p_union_x){
		cnt = count_intersecting_elements_merge_based(graph.adj_list_[pivot_candidate], P);
		if (cnt > max_neighbor_cnt){
			max_neighbor_cnt = cnt;
			pivot_u = pivot_candidate;
		}
	}

	vector<int> new_candidates;
	set_difference_merge_based(P, graph.adj_list_[pivot_u], new_candidates);

	for(auto w : new_candidates){
		R.push_back(w); 
		vector<int> intersection_P, intersection_X;
		set_intersection_merge_based(P, graph.adj_list_[w], intersection_P);
		set_intersection_merge_based(X, graph.adj_list_[w], intersection_X);

		bk_recursive(graph, R, intersection_P, intersection_X);
		
		R.pop_back(); // backtrack
		int pos_w = find_neighbor_pos(P, w);
		P.erase(P.begin() + pos_w);
		X.insert(lower_bound(X.begin(), X.end(), w), w); // preserves the ascending(degen	eracy) order
	}
}

void rmce(struct Graph &graph){
	// apply global reduction algorithms
	// changing an order of the reductions might cause some problems
	// intended order: global_edge_reduction -> global_vertex_reduction
	global_edge_reduction(graph);
	global_vertex_reduction(graph);

	// physically remove all deleted vertices and edge from the graph
	trim_graph(graph);
	// sorting the vertices based on their degeneracy orders
	graph.reorder(DEGENERACY);

	vector<int> R, P, X;

	vector<int> ignoreId(graph.v_count_, graph.v_count_);

	for(int v = 0; v < graph.v_count_; ++v){
		R.push_back(v);
		get_right_neighborhood(graph.adj_list_[v], v, P);
		get_left_neighborhood(graph.adj_list_[v], v, X);

		// maximality check reduction (reducing X by neighbor containment) 
		// Algorithm 6 forbiddenSetReduction
		vector<int> X_reduced;

		for(int u : X){
			if(ignoreId[u] >= v)
				X_reduced.push_back(u);
		}
		
		for(int u : P){
			auto u_pos = lower_bound(graph.adj_list_[u].begin(), graph.adj_list_[u].end(), u);
			int right_neighborhood_cnt = static_cast<int>(graph.adj_list_[u].end() - u_pos);
			int cnt = count_intersecting_elements_within_range(P, graph.adj_list_[u], graph.adj_list_[u].size() - right_neighborhood_cnt);

			if(right_neighborhood_cnt == cnt){
				ignoreId[u] = min(v, ignoreId[u]);
			}
		}

		X = move(X_reduced);

		// recursive call (BK-based algorithm)
		bk_recursive(graph, R, P, X);
		R.pop_back();
	}

	// bk_recursive(graph, R, P, X);
}
