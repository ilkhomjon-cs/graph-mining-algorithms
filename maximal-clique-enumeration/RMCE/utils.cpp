#include "utils.h"
#include <iostream>

using namespace std;
void print_graph(struct Graph &g){
	cout << "|V(G)| : " << g.v_count_ << "  |E(G)| : " << g.e_count_ << endl;
	for(int i = 0; i < g.v_count_; ++i){
		for(size_t j = 0; j < g.adj_list_[i].size(); ++j){
			cout << i << ", " << g.adj_list_[i][j] << endl;
		}
	}
}

void print_adj_list(struct Graph &g){
	cout << "|V(G)| : " << g.v_count_ << "  |E(G)| : " << g.e_count_ << endl;
	int n = g.v_count_;
	for(int i = 0; i < n; ++i){
		int old_u = g.new_to_old_[i];
		cout << "[" << old_u << "]: ";
		for(int j : g.adj_list_[i]){
			int old_v = g.new_to_old_[j];
			cout << old_v << ", ";
		}
		cout << endl;
	}
}

void print_maxclique_count(const struct Graph &g){
	cout << "Max. Clique count: " << g.maxclique_count << endl;

	if(g.output_mode_ == PRINT){
		size_t j = 0;
		for(size_t i = 0; i < g.maxclique_count; i++){
			cout <<  i << ") : {";
			for(; j < g.max_clique_offsets_[i]; ++j){
				cout << g.max_clique_vertices_[j] << ", ";
			}
			cout << "\b\b}" << endl;
			j = g.max_clique_offsets_[i];
		}
	}
}

// merge-based set intersection 
// this function considers deleted edges during the online reductions
bool has_at_least_k_existing_common_elements(const struct Graph &graph, int a, int b, int k){
	int i = 0, j = 0;
	int n_a = graph.adj_list_[a].size(), n_b = graph.adj_list_[b].size();   
	int cnt = 0; 

	if(k > min(n_a, n_b))
		return false;
	
	while(i < n_a && j < n_b){
		if(graph.edge_states_[a][i] == DELETED) {
			++i;
			continue;
		}
		if(graph.edge_states_[b][j] == DELETED) {
			++j;
			continue;
		}
		if(graph.adj_list_[a][i] == graph.adj_list_[b][j]){
			++i, ++j;
			++cnt;
			if(cnt == k)
				return true;
		}
		else if(graph.adj_list_[a][i] > graph.adj_list_[b][j]){
			++j;
		}
		else{
			++i;
		}
	}
	return false;
}

// merge-based set intersection 
int find_kth_existing_common_element(const struct Graph &graph, int a, int b, int k){
	int i = 0, j = 0;
	int n_a = graph.adj_list_[a].size(), n_b = graph.adj_list_[b].size();   
	int cnt = 0; 

	if(k > min(n_a, n_b))
		return -1;

	while(i < n_a && j < n_b){
		if(graph.edge_states_[a][i] == DELETED) {
			++i;
			continue;
		}
		if(graph.edge_states_[b][j] == DELETED) {
			++j;
			continue;
		}
		if(graph.adj_list_[a][i] == graph.adj_list_[b][j]){
			++cnt;
			if(cnt == k)
				return graph.adj_list_[a][i];
			++i, ++j;
		}
		else if(graph.adj_list_[a][i] > graph.adj_list_[b][j]){
			++j;
		}
		else{
			++i;
		}
	}
	return -1;
}
// merge-based set intersection 
int find_kth_common_element(const vector<int> &a, const vector<int> &b, int k){
	int i = 0, j = 0;
	int n_a = a.size(), n_b = b.size();   
	int cnt = 0; 

	if(k > min(n_a, n_b))
		return -1;

	while(i < n_a && j < n_b){
		if(a[i] == b[j]){
			++cnt;
			if(cnt == k)
				return a[i];
			++i, ++j;
		}
		else if(a[i] > b[j]){
			++j;
		}
		else{
			++i;
		}
	}
	return -1;
}

// merge-based set intersection 
bool has_at_least_k_common_elements(const vector<int> &a, const vector<int> &b, int k){
	int i = 0, j = 0;
	int n_a = a.size(), n_b = b.size();   
	int cnt = 0; 

	if(k > min(n_a, n_b))
		return false;

	while(i < n_a && j < n_b){
		if(a[i] == b[j]){
			++i, ++j;
			++cnt;
			if(cnt == k)
				return true;
		}
		else if(a[i] > b[j]){
			++j;
		}
		else{
			++i;
		}
	}
	return false;
}

int count_intersecting_elements_merge_based(const vector<int> &a, const vector<int> &b){
	int i = 0, j = 0;
	int n_a = a.size(), n_b = b.size();   
	int cnt = 0; 

	while(i < n_a && j < n_b){
		if(a[i] == b[j]){
			++i, ++j;
			++cnt;
		}
		else if(a[i] > b[j]){
			++j;
		}
		else{
			++i;
		}
	}
	return cnt;
}

size_t find_neighbor_pos(const vector<int>& neighbor, int v){
	auto it = lower_bound(neighbor.begin(), neighbor.end(), v);
	return distance(neighbor.begin(), it);
}
