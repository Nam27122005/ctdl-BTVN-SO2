import time
import random

def max_sliding_window(arr, k):
    n = len(arr)
    if k > n or k <= 0:
        print("Lỗi: k phải nằm trong khoảng [1, n]")
        return None, None

    current_sum = sum(arr[:k])
    max_sum = current_sum
    start_idx = 1

    for i in range(k, n):
        current_sum += arr[i] - arr[i - k]
        if current_sum > max_sum:
            max_sum = current_sum
            start_idx = i - k + 2  # Đánh số vị trí từ 1

    return max_sum, start_idx

def run_mandatory_tests():
    print("--- TEST BẮT BUỘC (PYTHON) ---")
    tests = [
        (9, 4, [1, 4, 2, 10, 2, 3, 1, 0, 20], 24, 6),
        (4, 2, [-3, -1, -4, -1], -4, 1),
        (3, 3, [5, 5, 5], 15, 1)
    ]

    for n, k, arr, exp_sum, exp_pos in tests:
        s, pos = max_sliding_window(arr, k)
        if s == exp_sum and pos == exp_pos:
            print(f"ĐẠT: tổng {s}, bắt đầu tại vị trí {pos}")
        else:
            print(f"LỖI: Kỳ vọng ({exp_sum}, {exp_pos}) nhưng thu được ({s}, {pos})")

def timing_benchmark():
    print("\n--- ĐO THỜI GIAN (n = 1.000.000, k = 1.000) ---")
    n, k = 1_000_000, 1_000
    arr = [random.randint(-10**9, 10**9) for _ in range(n)]

    start = time.perf_counter()
    s, pos = max_sliding_window(arr, k)
    t_opt = time.perf_counter() - start

    print(f"Cửa sổ trượt O(n): {t_opt:.6f}s | Kết quả: tổng {s} tại {pos}")

if __name__ == "__main__":
    run_mandatory_tests()
    timing_benchmark()