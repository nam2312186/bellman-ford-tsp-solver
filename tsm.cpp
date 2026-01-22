#include"tsm.h"

void copy(int currentPath[], int n, int* bestPath) {
    for (int i = 0; i < n; i++)
        bestPath[i] = currentPath[i];
    bestPath[n] = currentPath[0];
}

int firstMin(int G[20][20], int i, int n) {
    int min = 10000;
    for (int k = 0; k < n; k++)
        if (G[i][k] < min && i != k)
            min = G[i][k];
    return min;
}

int secondMin(int G[20][20], int i, int n) {
    int first = 10000, second = 10000;
    for (int j = 0; j < n; j++) {
        if (i == j)
            continue;
        if (G[i][j] <= first) {
            second = first;
            first = G[i][j];
        }
        else if (G[i][j] <= second && G[i][j] != first)
            second = G[i][j];
    }
    return second;
}

void TSPP(int G[20][20], int currentBound, int currentWeight, int level, int currentPath[], bool visited[], int n, int& minCost, int* bestPath) {
    if (level == n) {
        if (G[currentPath[level - 1]][currentPath[0]] != 0) {
            int currentCost = currentWeight + G[currentPath[level - 1]][currentPath[0]];
            if (currentCost < minCost) {
                copy(currentPath, n, bestPath);
                minCost = currentCost;
            }
        }
        return;
    }
    for (int i = 0; i < n; i++) {
        if (G[currentPath[level - 1]][i] != 0 && !visited[i]) {
            int temp = currentBound;
            currentWeight += G[currentPath[level - 1]][i];
            if (level == 1)
                currentBound -= ((firstMin(G, currentPath[level - 1], n) + firstMin(G, i, n)) / 2);
            else
                currentBound -= ((secondMin(G, currentPath[level - 1], n) + firstMin(G, i, n)) / 2);
            if (currentBound + currentWeight < minCost) {
                currentPath[level] = i;
                visited[i] = true;
                TSPP(G, currentBound, currentWeight, level + 1, currentPath, visited, n, minCost, bestPath);
            }
            currentWeight -= G[currentPath[level - 1]][i];
            currentBound = temp;
           for (int i = 0; i < n; ++i)
                visited[i] = false;
            for (int j = 0; j <= level - 1; j++)
                visited[currentPath[j]] = true;
        }
    }
    
}

void TSP(int G[20][20], int n, char st, int& minCost, int* bestPath) {
    int start = st - 'A';
    int* currentPath = new int[n + 1];
    bool* visited = new bool[n];

    int currentBound = 0;
    for (int i = 0; i < n + 1; ++i)
         currentPath[i] = -1;
    for (int i = 0; i < n; ++i)
         visited[i] = false;

    for (int i = 0; i < n; i++)
        currentBound += (firstMin(G, i, n) + secondMin(G, i, n));

   if (currentBound % 2 == 1)
    currentBound = currentBound / 2 + 1;
  else
    currentBound = currentBound / 2;

    visited[start] = true;
    currentPath[0] = start;

    TSPP(G, currentBound, 0, 1, currentPath, visited, n, minCost, bestPath);
    
    delete[] currentPath;
    delete[] visited;
}

string Traveling(int G[20][20], int n, char start) {
    int minCost = 10000;
    int bestminCost=10000;
    int* bestPath = new int[n + 1];
    int* bestminPath=new int[n+1];
   
    for(int i=0;i<n;i++)
    {
      TSP(G, n, i+'A', minCost, bestPath);
        if(minCost <bestminCost) 
        {
            bestminPath=bestPath;
            bestminCost=minCost;
        }
    }
   //cout<<bestminCost;
    string result = "";
    int indexStart=0;
    int st=start-'A';
    while(st!=bestminPath[indexStart])
    {
        indexStart++;
    }
    for(int i=indexStart;i<n;i++)
    {
          if(bestminPath[i]+'A'<'A'||bestminPath[i]+'A'>'Z') 
        {
            result="";
            break;
        }
        result += (bestminPath[i] + 'A');
        result += " ";
    }
     for (int i = 0; i <=indexStart; i++) {
         if(bestminPath[i]+'A'<'A'||bestminPath[i]+'A'>'Z') 
        {
            result="";
            break;
        }

        result += (bestminPath[i] + 'A');
        result += " ";
       
    }
    delete[] bestPath;
    return result;
}
