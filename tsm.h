#include<iostream>
#include<string>
#include<algorithm>
#include<iomanip>

using namespace std;

/* 3. Travelling sale man path calculation: write function Traveling() to calculate the shortest
way to go over all the vertices in the graph and go back to the starting vertex.*/


// Sao chép đường đi hiện tại (currentPath) sang đường đi tốt nhất (bestPath) đã tìm thấy cho đến thời điểm hiện tại.
void copy(int currentPath[], int n, int* bestPath);

//Tìm cạnh có trọng số (chi phí) nhỏ nhất kết nối đến đỉnh i.
int firstMin(int G[20][20], int i, int n);

//Tìm cạnh có trọng số nhỏ thứ hai kết nối đến đỉnh i.
int secondMin(int G[20][20], int i, int n);

//Hàm đệ quy chính để giải quyết bài toán Người du lịch (TSP) bằng kỹ thuật nhánh cận (Branch and Bound).
void TSPP(int G[20][20], int currentBound, int currentWeight, int level, int currentPath[], bool visited[], int n, int& minCost, int* bestPath);

//Khởi tạo các biến cần thiết và bắt đầu quá trình giải quyết TSP.
void TSP(int G[20][20], int n, char st, int& minCost, int* bestPath);

//Cung cấp các biến cần thiết để giải quyết TSP và lấy kết quả dưới dạng chuỗi.
string Traveling(int G[20][20], int n, char start);