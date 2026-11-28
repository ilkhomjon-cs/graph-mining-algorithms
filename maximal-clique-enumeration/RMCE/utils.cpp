#include "utils.h"
#include <iostream>

using namespace std;
void print_graph(struct Graph g){
	for(int i = 0; i < g.v_count_; ++i){
		for(size_t j = 0; j < g.adj_list_[i].size(); ++j){
			cout << i << ", " << g.adj_list_[i][j] << endl;
		}
	}
}

void print_adj_list(struct Graph g){
	int n = g.v_count_;
	for(int i = 0; i < n; ++i){
		int old_u = g.new_to_old[i];
		cout << "[" << old_u << "]: ";
		for(int j : g.adj_list_[i]){
			int old_v = g.new_to_old[j];
			cout << old_v << ", ";
		}
		cout << endl;
	}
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
			if(cnt == k)
				return a[i];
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
