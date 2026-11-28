#include <cstdlib>
#include <algorithm>
#include <queue>
#include <climits>
#include <iostream>

#include "graph.h"
#include "utils.h"
#include "graph_algo.h"

using namespace std;

vector<bool> is_touched;
int main(int argc, char **argv){
	if(argc != 2){
		cout << "example:"<< argv[0] << "<input_file.txt>" << endl;
		return 0;
	}

	Graph graph(argv[1]);
	/* is_touched.resize(graph.v_count_, false); */

	/* cout << "DFS:" << endl; */
	/* dfs_traverse(graph, 0); */

	/* cout << "BFS:" << endl; */
	/* bfs_traverse(graph, 0); */

	/* shortest_distance(graph, 0); */

	print_adj_list(graph);
	graph.reorder(DEGENERACY); // sort and rearrange the graph vertices
	printf("After Degeneracy order:\n");
	print_adj_list(graph);
	return 0;
}
