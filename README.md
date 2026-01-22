# Bài Tập Lớn - Cấu Trúc Dữ Liệu
## DS_CO1007_SEM_232

### Mô tả dự án
Dự án này triển khai hai thuật toán đồ thị quan trọng trong môn Cấu trúc Dữ liệu:
1. **Thuật toán Bellman-Ford**: Tìm đường đi ngắn nhất từ một đỉnh nguồn đến các đỉnh khác trong đồ thị có trọng số
2. **Bài toán người bán hàng (TSP - Traveling Salesman Problem)**: Tìm chu trình Hamilton có tổng trọng số nhỏ nhất sử dụng phương pháp Nhánh và Cận (Branch and Bound)

### Cấu trúc dự án
```
ctrr/
├── main.cpp              # File chương trình chính với các test case
├── bellman.h             # Header file thuật toán Bellman-Ford
├── bellman.cpp           # Implementation thuật toán Bellman-Ford
├── tsm.h                 # Header file thuật toán TSP
├── tsm.cpp               # Implementation thuật toán TSP
└── README.md             # File này
```

### Các chức năng chính

#### 1. Thuật toán Bellman-Ford
- **Hàm `BF()`**: Thực hiện một vòng lặp relaxation của thuật toán Bellman-Ford
  - Khởi tạo mảng khoảng cách khi lần đầu gọi
  - Cập nhật khoảng cách ngắn nhất và đỉnh trước
  - Sử dụng giá trị 100000 để đại diện cho vô cực

- **Hàm `BF_Path()`**: Tìm đường đi ngắn nhất giữa hai đỉnh
  - Chạy BF() trong n-1 vòng lặp
  - Truy vết đường đi từ mảng predecessor
  - Trả về chuỗi đường đi dạng "A->B->C->D"

**Đặc điểm kỹ thuật:**
- Độ phức tạp: O(V×E)
- Xử lý đồ thị có cạnh âm
- Đỉnh được đặt tên bằng ký tự 'A', 'B', 'C'...

#### 2. Thuật toán TSP (Branch and Bound)
- **Hàm `firstMin()` và `secondMin()`**: Tìm cạnh nhỏ nhất và nhỏ thứ hai từ một đỉnh
  - Dùng để tính cận dưới (lower bound)

- **Hàm `TSPP()`**: Hàm đệ quy giải TSP
  - Tính cận dưới: (tổng cạnh min + tổng cạnh min thứ 2) / 2
  - Cắt tỉa nhánh khi cận dưới >= kết quả tốt nhất hiện tại
  - Backtracking để thử tất cả các khả năng

- **Hàm `TSP()`**: Khởi tạo và giải TSP từ một đỉnh xuất phát
  
- **Hàm `Traveling()`**: Tìm chu trình tốt nhất
  - Thử tất cả các đỉnh xuất phát
  - Định dạng lại kết quả theo đỉnh bắt đầu mong muốn

**Đặc điểm kỹ thuật:**
- Độ phức tạp: O(n!)
- Tối ưu hóa bằng cắt tỉa nhánh
- Đảm bảo tìm được lời giải tối ưu

### Cách biên dịch và chạy

#### Yêu cầu hệ thống
- Compiler: g++ (MinGW trên Windows hoặc GCC trên Linux/Mac)
- C++ Standard: C++11 trở lên

#### Biên dịch
```bash
# Sử dụng g++
g++ -o main.exe main.cpp bellman.cpp tsm.cpp

# Hoặc sử dụng task build có sẵn trong VS Code
# Nhấn Ctrl+Shift+B
```

#### Chạy chương trình
```bash
# Trên Windows
.\main.exe

# Trên Linux/Mac
./main
```

### Ví dụ sử dụng

#### Test Case 1: Bellman-Ford từng bước
```cpp
// Đồ thị G2 với 8 đỉnh
int G2[8][8] = {
    {0, 10, 5, 100000, 100000, 100000, 100000, 100000},
    {100000, 0, 2, 1, 100000, 100000, 100000, 100000},
    // ...
};

// Chạy từng iteration và in kết quả
for (int i = 0; i < 7; i++) {
    BF(G2, 8, 'A', BF_Value, BF_Previous);
    // In BF_Value và BF_Previous
}
```

#### Test Case 2: Tìm đường đi ngắn nhất
```cpp
// Tìm đường từ A đến D trong đồ thị G1
cout << BF_Path(G1, 12, 'A', 'D');
// Output: A->B->C->D (hoặc đường đi ngắn nhất tương ứng)
```

#### Test Case 3: Traveling Salesman Problem
```cpp
// Tìm chu trình TSP bắt đầu từ A
cout << Traveling(G, 12, 'A');
// Output: A->B->..->Z->A với tổng chi phí nhỏ nhất
```

### Cấu trúc dữ liệu

#### Biểu diễn đồ thị
- Ma trận kề (Adjacency Matrix): `int graph[V][V]`
- Kích thước tối đa: 20×20
- Giá trị 100000: Đại diện cho vô cực (không có cạnh nối)
- Đỉnh: Ký tự 'A' đến 'Z' (chuyển đổi thành chỉ số 0-25)

#### Mảng dữ liệu
- `BFValue[]`: Lưu khoảng cách ngắn nhất từ đỉnh nguồn
- `BFPre[]`: Lưu đỉnh trước trong đường đi ngắn nhất
- `visited[]`: Đánh dấu các đỉnh đã thăm (TSP)
- `finalPath[]`: Lưu chu trình tốt nhất tìm được (TSP)

### Thuật toán chi tiết

#### Bellman-Ford Algorithm
1. **Khởi tạo**: Đặt khoảng cách đến đỉnh nguồn = 0, các đỉnh khác = ∞
2. **Relaxation**: Lặp (n-1) lần, với mỗi cạnh (u,v):
   - Nếu dist[u] + weight(u,v) < dist[v]
   - Cập nhật dist[v] = dist[u] + weight(u,v)
   - Ghi nhận predecessor[v] = u
3. **Truy vết**: Đi ngược từ đỉnh đích về đỉnh nguồn qua mảng predecessor

#### TSP Branch and Bound
1. **Tính cận dưới**: 
   - Với mỗi đỉnh, lấy 2 cạnh nhỏ nhất
   - Lower Bound = (Σ(min1 + min2) cho tất cả đỉnh) / 2

2. **Nhánh (Branching)**:
   - Thử thăm mỗi đỉnh chưa được thăm
   - Tạo nhánh mới cho mỗi lựa chọn

3. **Cận (Bounding)**:
   - Tính cận dưới mới cho nhánh hiện tại
   - Nếu cận >= kết quả tốt nhất → Cắt tỉa nhánh

4. **Backtracking**:
   - Quay lui và thử các nhánh khác
   - Cập nhật kết quả tốt nhất khi tìm được chu trình

### Kết quả mong đợi

Chương trình sẽ in ra:
1. **Bellman-Ford từng bước**: Hiển thị BF_Value và BF_Previous sau mỗi iteration
2. **Đường đi ngắn nhất**: Chuỗi đỉnh từ nguồn đến đích (VD: "A->B->C->D")
3. **Chu trình TSP tối ưu**: Chu trình thăm tất cả các đỉnh với tổng chi phí nhỏ nhất

### Lưu ý kỹ thuật

- Giá trị 100000 được dùng làm "vô cực" cho các cạnh không tồn tại
- Đỉnh được đánh số từ 'A', chuyển đổi thành index: `start - 'A'`
- TSP chỉ áp dụng cho đồ thị đầy đủ (complete graph)
- Bellman-Ford có thể xử lý cạnh âm nhưng không có chu trình âm

### Giới hạn

- Số đỉnh tối đa: 20 (giới hạn mảng)
- Đỉnh phải nằm trong khoảng 'A' đến 'T' (20 ký tự đầu)
- Trọng số cạnh: Số nguyên trong phạm vi int
- TSP: Độ phức tạp tăng nhanh với số đỉnh lớn (>15)

### Tác giả
- Môn học: Cấu trúc Dữ liệu (DS_CO1007)
- Học kỳ: 232
- Năm: Năm 1 Đại học

### Tài liệu tham khảo
- Introduction to Algorithms (CLRS) - Bellman-Ford Algorithm
- Traveling Salesman Problem - Branch and Bound Method
- Graph Algorithms - Shortest Path and Optimization

---

**Ngày hoàn thành**: Tháng 1/2026
