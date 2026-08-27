import random
import time

# 1. CÁC THUẬT TOÁN
def max_subarray_n3(arr):
    n = len(arr)
    best = arr[0]
    for i in range(n):
        for j in range(i, n):
            current_sum = sum(arr[i:j+1])
            best = max(best, current_sum)
    return best

def max_subarray_n2(arr):
    n = len(arr)
    best = arr[0]
    for i in range(n):
        current_sum = 0
        for j in range(i, n):
            current_sum += arr[j]
            best = max(best, current_sum)
    return best

def max_subarray_kadane(arr):
    best = arr[0]
    current_max = arr[0]
    for x in arr[1:]:
        current_max = max(x, current_max + x)
        best = max(best, current_max)
    return best

# 2. KIỂM THỬ BẮT BUỘC
def run_mandatory_tests():
    print("--- TEST BẮT BUỘC (PYTHON) ---")
    tests = [
        ([4, -3, 5, -2, -1, 2, 6, -9], 11),
        ([-5, -2, -9], -2),
        ([1, 2, 3, 4], 10),
        ([-2, 1, -3, 4, -1, 2, 1, -5, 4], 6),
        ([0, -1, 0], 0)
    ]
    for arr, expected in tests:
        res1 = max_subarray_n3(arr)
        res2 = max_subarray_n2(arr)
        res3 = max_subarray_kadane(arr)
        if res1 == res2 == res3 == expected:
            print(f"ĐẠT: Mảng {arr} -> Kết quả: {expected}")
        else:
            print(f"LỖI: Mảng {arr} | Kỳ vọng: {expected}")

# 3. KIỂM THỬ TỰ ĐỘNG
def auto_test():
    print("\n--- KIỂM THỬ TỰ ĐỘNG 1000 TESTS (PYTHON) ---")
    for _ in range(1000):
        n = random.randint(1, 50)
        arr = [random.randint(-50, 50) for _ in range(n)]
        a1, a2, a3 = max_subarray_n3(arr), max_subarray_n2(arr), max_subarray_kadane(arr)
        if not (a1 == a2 == a3):
            print(f"LỆCH KẾT QUẢ TẠI MẢNG: {arr}")
            return
    print("OK - Toàn bộ 1000 mảng ngẫu nhiên đều khớp!")

# 4. ĐO THỜI GIAN VÀ TỈ LỆ
def timing_test():
    print("\n--- BẢNG THỜI GIAN VÀ TỈ LỆ T(2n)/T(n) (PYTHON) ---")
    ns = [200, 400, 800]
    t_n3, t_n2, t_n1 = [], [], []

    for n in ns:
        arr = [random.randint(-50, 50) for _ in range(n)]
        
        start = time.perf_counter()
        max_subarray_n3(arr)
        t_n3.append(time.perf_counter() - start)

        start = time.perf_counter()
        max_subarray_n2(arr)
        t_n2.append(time.perf_counter() - start)

        start = time.perf_counter()
        max_subarray_kadane(arr)
        t_n1.append(time.perf_counter() - start)

        print(f"n = {n:3d} | O(n^3): {t_n3[-1]:.6f}s | O(n^2): {t_n2[-1]:.6f}s | O(n): {t_n1[-1]:.6f}s")

    print("\nSo sánh tỉ lệ T(2n)/T(n):")
    print(f"O(n^3) (Dự đoán ~8x): 200->400: {t_n3[1]/t_n3[0]:.2f}x | 400->800: {t_n3[2]/t_n3[1]:.2f}x")
    print(f"O(n^2) (Dự đoán ~4x): 200->400: {t_n2[1]/t_n2[0]:.2f}x | 400->800: {t_n2[2]/t_n2[1]:.2f}x")
    print(f"O(n)   (Dự đoán ~2x): 200->400: {t_n1[1]/t_n1[0]:.2f}x | 400->800: {t_n1[2]/t_n1[1]:.2f}x")

if __name__ == "__main__":
    run_mandatory_tests()
    auto_test()
    timing_test()
    