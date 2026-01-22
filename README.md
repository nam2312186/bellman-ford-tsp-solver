# Graph Algorithms Implementation
## Bellman-Ford & Traveling Salesman Problem

[![Language](https://img.shields.io/badge/Language-C++-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/C%2B%2B-11-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B11)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

### Overview
A comprehensive C++ implementation of two fundamental graph algorithms for the Data Structures course (DS_CO1007):

1. **Bellman-Ford Algorithm**: Single-source shortest path algorithm that handles weighted graphs, including those with negative edge weights
2. **Traveling Salesman Problem (TSP)**: Optimal Hamiltonian cycle solution using Branch and Bound optimization technique

### Project Structure
```
ctrr/
├── main.cpp              # Main program with test cases
├── bellman.h             # Bellman-Ford algorithm header
├── bellman.cpp           # Bellman-Ford implementation
├── tsm.h                 # TSP algorithm header
├── tsm.cpp               # TSP Branch and Bound implementation
└── README.md             # This file
```

### Key Features

#### 1. Bellman-Ford Algorithm
- **`BF()` Function**: Performs one relaxation iteration of Bellman-Ford algorithm
  - Initializes distance array on first call
  - Updates shortest distances and predecessor array
  - Uses 100000 as infinity representation

- **`BF_Path()` Function**: Finds shortest path between two vertices
  - Executes BF() for n-1 iterations
  - Backtracks path using predecessor array
  - Returns path string in format "A->B->C->D"

**Technical Specifications:**
- Time Complexity: O(V×E)
- Handles graphs with negative edges
- Vertices labeled as characters 'A', 'B', 'C'...

#### 2. TSP (Branch and Bound)
- **`firstMin()` & `secondMin()` Functions**: Find smallest and second smallest edges from a vertex
  - Used for lower bound calculation

- **`TSPP()` Function**: Recursive TSP solver
  - Calculates lower bound: (sum of min edges + sum of 2nd min edges) / 2
  - Prunes branches when lower bound ≥ current best result
  - Implements backtracking to explore all possibilities

- **`TSP()` Function**: Initializes and solves TSP from a starting vertex
  
- **`Traveling()` Function**: Finds optimal tour
  - Tests all possible starting vertices
  - Reformats result to begin from specified vertex

**Technical Specifications:**
- Time Complexity: O(n!)
- Optimized with branch pruning
- Guarantees optimal solution

### Build & Run

#### Requirements
- Compiler: g++ (MinGW on Windows or GCC on Linux/Mac)
- C++ Standard: C++11 or higher

#### Compilation
```bash
# Using g++
g++ -o main.exe main.cpp bellman.cpp tsm.cpp

# Or use VS Code build task
# Press Ctrl+Shift+B
```

#### Execution
```bash
# Windows
.\main.exe

# Linux/Mac
./main
```

### Usage Examples

#### Test Case 1: Step-by-Step Bellman-Ford
```cpp
// Graph G2 with 8 vertices
int G2[8][8] = {
    {0, 10, 5, 100000, 100000, 100000, 100000, 100000},
    {100000, 0, 2, 1, 100000, 100000, 100000, 100000},
    // ...
};

// Run each iteration and print results
for (int i = 0; i < 7; i++) {
    BF(G2, 8, 'A', BF_Value, BF_Previous);
    // Print BF_Value and BF_Previous arrays
}
```

#### Test Case 2: Finding Shortest Path
```cpp
// Find path from A to D in graph G1
cout << BF_Path(G1, 12, 'A', 'D');
// Output: A->B->C->D (or corresponding shortest path)
```

#### Test Case 3: Solving TSP
```cpp
// Find TSP tour starting from A
cout << Traveling(G, 12, 'A');
// Output: A->B->..->Z->A with minimum total cost
```

### Data Structures

#### Graph Representation
- Adjacency Matrix: `int graph[V][V]`
- Maximum size: 20×20
- Value 100000: Represents infinity (no edge exists)
- Vertices: Characters 'A' to 'Z' (converted to indices 0-25)

#### Arrays
- `BFValue[]`: Stores shortest distances from source vertex
- `BFPre[]`: Stores predecessor vertices in shortest path
- `visited[]`: Marks visited vertices (TSP)
- `finalPath[]`: Stores the best tour found (TSP)

### Algorithm Details

#### Bellman-Ford Algorithm
1. **Initialization**: Set distance to source = 0, all others = ∞
2. **Relaxation**: Iterate (n-1) times, for each edge (u,v):
   - If dist[u] + weight(u,v) < dist[v]
   - Update dist[v] = dist[u] + weight(u,v)
   - Record predecessor[v] = u
3. **Path Reconstruction**: Backtrack from destination to source using predecessor array

#### TSP Branch and Bound
1. **Lower Bound Calculation**: 
   - For each vertex, find 2 smallest edges
   - Lower Bound = (Σ(min1 + min2) for all vertices) / 2

2. **Branching**:
   - Try visiting each unvisited vertex
   - Create new branch for each choice

3. **Bounding**:
   - Calculate new lower bound for current branch
   - If bound ≥ best result → Prune branch

4. **Backtracking**:
   - Return and try other branches
   - Update best result when Hamiltonian cycle found

### Expected Output

The program produces:
1. **Step-by-Step Bellman-Ford**: Displays BF_Value and BF_Previous after each iteration
2. **Shortest Path**: Vertex sequence from source to destination (e.g., "A->B->C->D")
3. **Optimal TSP Tour**: Cycle visiting all vertices with minimum total cost

### Technical Notes

- Value 100000 represents "infinity" for non-existent edges
- Vertices numbered from 'A', converted to index: `start - 'A'`
- TSP only applicable to complete graphs
- Bellman-Ford handles negative edges but not negative cycles

### Limitations

- Maximum vertices: 20 (array limit)
- Vertices must be in range 'A' to 'T' (first 20 characters)
- Edge weights: Integers within int range
- TSP: Complexity grows rapidly with vertices >15

### Author
- Course: Data Structures (DS_CO1007)
- Semester: 232
- Academic Year: Year 1

### References
- Introduction to Algorithms (CLRS) - Bellman-Ford Algorithm
- Traveling Salesman Problem - Branch and Bound Method
- Graph Algorithms - Shortest Path and Optimization

---

**Completion Date**: January 2026
