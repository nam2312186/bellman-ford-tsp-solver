#include<iostream>
#include<string>
#include<algorithm>
#include<iomanip>
#include <fstream>
#include <climits>
#include <cstring>

using namespace std;

//Task 1: Bellman - Ford calculation : function BF() to calculate 1 step of Bellman - Ford on an input graph.
void BF(int graph[][20], int numV, char start, int BFValue[], int BFPre[]);

//2. Bellman-Ford path: Write function BF_Path() to return a string containing the BellmanFord path from input start and goal vertices
string BF_Path(int graph[][20], int numV, char start, char finish);
