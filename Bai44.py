import time
import random
import sys

# Sửa lỗi hiển thị tiếng Việt trên terminal Windows
sys.stdout.reconfigure(encoding='utf-8')

# Thuật toán Sắp xếp chọn (Selection Sort) - Độ phức tạp O(n^2)
def selection_sort(arr):
    n = len(arr)
    for i in range(n):
        min_idx = i
        for j in range(i + 1, n):
            if arr[j] < arr[min_idx]:
                min_idx = j
        arr[i], arr[min_idx] = arr[min_idx], arr[i]

def measure_time(n, runs=3):
    best_time = float('inf')
    for _ in range(runs):
        arr = [random.randint(1, 10000) for _ in range(n)]
        start = time.perf_counter()
        selection_sort(arr)
        end = time.perf_counter()
        best_time = min(best_time, end - start) # Lấy giá trị nhỏ nhất
    return best_time

sizes = [500, 1000, 2000, 4000]
times = []

print(f"{'n':<8}{'Thời gian T(n) (s)':<22}{'Tỉ lệ T(2n)/T(n)':<20}")
print("-" * 50)

for i, n in enumerate(sizes):
    t = measure_time(n)
    times.append(t)
    if i == 0:
        print(f"{n:<8}{t:<22.6f}{'-':<20}")
    else:
        ratio = times[i] / times[i-1]
        print(f"{n:<8}{t:<22.6f}{ratio:<20.2f}")

# --- MÃ VẼ ĐỒ THỊ (Mở comment nếu máy đã cài matplotlib) ---
# import matplotlib.pyplot as plt
# plt.plot(sizes, times, 'ro-', label='Thời gian thực tế T(n)')
# plt.xlabel('Kích thước mảng n')
# plt.ylabel('Thời gian (giây)')
# plt.title('Đồ thị thời gian chạy của Thuật toán O(n^2)')
# plt.grid(True)
# plt.legend()
# plt.savefig('dothi_O_n2.png') # Lưu ảnh đồ thị vào thư mục
# plt.show()