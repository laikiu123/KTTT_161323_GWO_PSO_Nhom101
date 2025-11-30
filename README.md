# Thuật Toán Lai Hybrid GWO–PSO bằng Ngôn Ngữ C

## Mục tiêu chương trình

Chương trình này triển khai **thuật toán tối ưu meta-heuristic lai giữa Grey Wolf Optimization (GWO) và Particle Swarm Optimization (PSO)** để giải bài toán tối ưu hàm Sphere – một trong những **hàm kiểm tra (benchmark function)** phổ biến nhất trong lĩnh vực tối ưu.

-> Hàm mục tiêu cần tối ưu (minimize) là:

\[
f(x) = \sum_{i=1}^{n} x_i^2
\]

Hàm Sphere có **nghiệm tối ưu toàn cục tại:**

\[
x_1 = x_2 = \dots = x_n = 0
\quad \Rightarrow \quad
f(x) = 0
\]

Mục tiêu của thuật toán là **tìm ra bộ giá trị của vector \( x \)** sao cho **giá trị hàm mục tiêu là nhỏ nhất**, càng gần 0 càng tốt.

---

## Input – Thông số đầu vào của chương trình

Chương trình **không nhận dữ liệu từ bàn phím**, mà các tham số đầu vào được **khai báo trực tiếp trong mã nguồn** như sau:

| Tham số         | Ý nghĩa                                           | Giá trị mặc định |
|-----------------|---------------------------------------------------|------------------|
| `DIM`           | Số chiều của bài toán (số biến cần tối ưu)        | 5                |
| `N_WOLVES`      | Số lượng sói (kích thước quần thể)                | 15               |
| `MAX_ITER`      | Số vòng lặp tối ưu hóa                            | 100              |
| `LB`, `UB`      | Giới hạn dưới và trên của mỗi biến                | -10 đến 10       |
| `w`, `c1`, `c2` | Tham số PSO (trọng số quán tính và hệ số học hỏi) | 0.5, 1.5, 1.5    |

Các giá trị này có thể dễ dàng thay đổi trong mã nguồn để thử nghiệm với các bài toán khác.

---

## Output – Kết quả chương trình xuất ra

Sau khi chạy, chương trình sẽ hiển thị:

### 1️Diễn biến hội tụ theo từng vòng lặp:

```
Iter 1  | Best fitness = 8.56607068
Iter 5  | Best fitness = 0.44391483
Iter 10 | Best fitness = 0.02245611
Iter 20 | Best fitness = 0.00000743
Iter 35 | Best fitness = 0.00000000
...
Iter 100 | Best fitness = 0.00000000
```

Giá trị **fitness giảm dần** cho thấy thuật toán **đang dần tiến về nghiệm tối ưu**.

---

### Nghiệm tối ưu tìm được (giá trị tốt nhất của vector x):

```
Best Solution Found:
0.000000  0.000000  -0.000000  -0.000000  0.000000
Fitness = 0.00000000
```

Ý nghĩa:

| Biểu hiện            | Giải thích                                         |
|----------------------|----------------------------------------------------|
| Các biến x rất gần 0 | Thuật toán đã tìm được nghiệm gần tối ưu toàn cục  |
| Fitness ≈ 0          | Giá trị hàm mục tiêu tối ưu (minimize thành công)  |
| Dấu `-0.000000`      | Do làm tròn số âm rất nhỏ (≈ -1e-10), vẫn coi là 0 |

---

## Ý nghĩa kết quả

- Kết quả hội tụ về gần **(0, 0, 0, 0, 0)** là **hoàn toàn chính xác** với bài toán Sphere.
- Giá trị **Fitness → 0** chứng tỏ thuật toán hoạt động tốt.
- Thuật toán lai **GWO–PSO** cho thấy **khả năng hội tụ nhanh và chính xác hơn** so với GWO hoặc PSO thuần túy.

---

## Có thể mở rộng sang bài toán nào?

Chỉ cần thay hàm `objective()` trong code, có thể áp dụng vào các bài toán kỹ thuật thực tế như:

✔ Pressure Vessel Design  
✔ Designing Spring / Welded Beam  
✔ Feature Selection trong Machine Learning  
✔ Vehicle Routing / Scheduling / Path Optimization  

---
