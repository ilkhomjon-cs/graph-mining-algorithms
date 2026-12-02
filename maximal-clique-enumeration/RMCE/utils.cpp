#include "utils.h"
#include <algorithm>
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
		cout << "[" << old_u << "]: {";
		for(int j : g.adj_list_[i]){
			int old_v = g.new_to_old_[j];
			cout << old_v << ", ";
		}
		cout << "\b\b \b}";
		cout << endl;
	}
}

void print_maxclique_count(const struct Graph &g){
	cout << "Max. Clique count: " << g.maxclique_count_ << endl;

	if(g.output_mode_ == PRINT){
		size_t j = 0;
		for(size_t i = 0; i < g.maxclique_count_; i++){
			cout <<  i + 1 << ") {";
			for(; j < g.max_clique_offsets_[i]; ++j){
				cout << g.max_clique_vertices_[j] << ", ";
			}
			cout << "\b\b \b}" << endl;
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
		else if(graph.adj_list_[a][i] < graph.adj_list_[b][j]){
			++i;
		}
		else{
			++j;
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
		else if(graph.adj_list_[a][i] < graph.adj_list_[b][j]){
			++i;
		}
		else{
			++j;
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
		else if(a[i] < b[j]){
			++i;
		}
		else{
			++j;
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
		else if(a[i] < b[j]){
			++i;
		}
		else{
			++j;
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
		else if(a[i] < b[j]){
			++i;
		}
		else{
			++j;
		}
	}
	return cnt;
}

int count_intersecting_elements_within_range(const vector<int> &a, const vector<int> &b, int starting_pos){
	int i = 0, j = starting_pos;
	int n_a = a.size(), n_b = b.size();   
	int cnt = 0; 

	if(j >= n_b)
		return 0;

	while(i < n_a && j < n_b){
		if(a[i] == b[j]){
			++i, ++j;
			++cnt;
		}
		else if(a[i] < b[j]){
			++i;
		}
		else{
			++j;
		}
	}
	return cnt;
}

size_t find_neighbor_pos(const vector<int>& neighbor, int v){
	// this function assumes that neighbor contains v 
	auto it = lower_bound(neighbor.begin(), neighbor.end(), v);
	return distance(neighbor.begin(), it);
}

// performs set intersection operation: a and b
void set_intersection_merge_based(const vector<int> &a, const vector<int> &b, vector<int> &intersect_set){
	int n_a = a.size(), n_b = b.size();
	int i = 0, j = 0;

	while(i < n_a && j < n_b){
		if(a[i] == b[j]){
			intersect_set.push_back(a[i]);
			++i, ++j;
		}
		else if(a[i] < b[j]){
			++i;
		}
		else{
			++j;
		}
	}
}

// performs set difference operation: a \ b
void set_difference_merge_based(const vector<int> &a, const vector<int> &b, vector<int> &diff_set){
	int n_a = a.size(), n_b = b.size();
	int i = 0, j = 0;

	while(i < n_a && j < n_b){
		if(a[i] == b[j]){
			++i, ++j;
		}
		else if(a[i] < b[j]){
			diff_set.push_back(a[i]);
			++i;
		}
		else{
			++j;
		}
	}

	// add remaining values from a to diff_set
	while(i < n_a){
		diff_set.push_back(a[i]);
		++i;
	}
}

// performs set union operation: a U b
void set_union_merge_based(const vector<int> &a, const vector<int> &b, vector<int> &union_set){
	int n_a = a.size(), n_b = b.size();
	int i = 0, j = 0;

	while(i < n_a && j < n_b){
		if(a[i] == b[j]){
			union_set.push_back(a[i]);
			++i, ++j;
		}
		else if(a[i] < b[j]){
			union_set.push_back(a[i]);
			++i;
		}
		else{
			union_set.push_back(b[j]);
			++j;
		}
	}

	// add remaining values from a to union_set
	while(i < n_a){
		union_set.push_back(a[i]);
		++i;
	}

	// add remaining values from b to union_set
	while(j < n_b){
		union_set.push_back(b[j]);
		++j;
	}
}

bool is_subset(const vector<int> subset, const vector<int> set){
	int n_subset = subset.size(), n_set = set.size();

	if(n_subset > n_set)
		return false;

	int i = 0, j = 0, cnt = 0;

	while(i < n_subset && j < n_set){
		if(subset[i] == set[j]){
			++cnt;
			++i;
			++j;
		}
		else if(subset[i] < set[j]){
			++i;
			return false;
		}
		else{
			++j;
		}
	}

	if(i != cnt)
		return false;

	return true;
}

