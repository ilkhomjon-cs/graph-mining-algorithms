#include "rmce.h"
#include "maxclique_utils.h"
#include "utils.h"

using namespace std;

void bk_recursive(vector<int> &R, vector<int> &P, vector<int> &X){
	// apply dynamic reduction 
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
	// for(int i = 0; i < graph.v_count_; ++i){
	// 	// maximality check reduction 
		
	// 	// recursive call (BK-based algorithm)
	// 	bk_recursive(R, P, X);
		
	// }

}
