#include <vector>
#include <queue>
#include <limits>
#include <iostream>

#include "graph.h"
#include "graph_algo.h"


using namespace std;
const float FLT_MAX = numeric_limits<float>::max();

void bfs_traverse(struct Graph g, int source){
	queue<int> q;
	vector<bool> is_visited;
	is_visited.resize(g.v_count_, false);
	q.push(source);
	is_visited[source] = true;

	int vertex;
	while(!q.empty()){
		vertex = q.front();
		q.pop();
		for(size_t i = 0; i < g.adj_list_[vertex].size(); ++i){
			if(is_visited[g.adj_list_[vertex][i]] == false){
				q.push(g.adj_list_[vertex][i]);
				is_visited[g.adj_list_[vertex][i]] = true;	
				cout << "[" << vertex << "] -> [" << g.adj_list_[vertex][i] << "]" << endl;
			}
		}
	}

}

extern vector<bool> is_touched;
void dfs_traverse(struct Graph g, int source){
	/* cout << "[" << source << "] -> "; */
	/* g.is_visited[source] = true; */
	is_touched[source] = true;
	
	for(size_t i = 0; i < g.adj_list_[source].size(); ++i){
		/* cout << "[" << source << "] -> [" << g.adj_list_[source][i] << "]"<< endl; */ 
		if(is_touched[g.adj_list_[source][i]] == false){
			cout << "[" << source << "] -> [" << g.adj_list_[source][i] << "]"<< endl; 
			dfs_traverse(g, g.adj_list_[source][i]);
		}
	}	
}

void shortest_distance(struct Graph g, int start){
	vector<float> distance;
	distance.resize(g.v_count_, FLT_MAX);
	distance[start] = 0;

	int u;

	for(int i = 0; i < g.v_count_; ++i){
		for(size_t j = 0; j < g.adj_list_[i].size(); ++j){
			u = g.adj_list_[i][j];
			if(distance[u] > distance[i] + g.adj_list_weight_[i][j]){
				distance[u] = distance[i] + g.adj_list_weight_[i][j];
			}
		}
	}

	cout << "Source vertex: " << start;
	for(size_t i = 0; i < distance.size(); ++i){
		cout << "-> [" << i << "]: " << distance[i] << endl;
	}
}
