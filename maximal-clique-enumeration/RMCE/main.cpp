#include <cstdlib>
#include <algorithm>
#include <queue>
#include <climits>
#include <iostream>

#include "utils.h"
#include "rmce.h"

using namespace std;

vector<bool> is_touched;
int main(int argc, char **argv){
	if(argc != 2){
		cout << "example: "<< argv[0] << "<input_file.txt>" << endl;
		return 0;
	}

	Graph graph(argv[1], PRINT);

	print_adj_list(graph);
	rmce(graph);
	cout << "after Global Reduction" << endl;
	print_adj_list(graph);
	print_maxclique_count(graph);
	return 0;
}
