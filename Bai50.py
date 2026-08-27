import random
import time
import sys

# Khắc phục lỗi font tiếng Việt trên Terminal Windows
sys.stdout.reconfigure(encoding='utf-8')

def euclidean_distance_sq(u, v):
    # Dùng bình phương khoảng cách để tránh căn bậc hai (giúp tối ưu tốc độ)
    return sum((a - b) ** 2 for a, b in zip(u, v))

def classify_all(train_data, test_data):
    for q in test_data:
        min_dist = float('inf')
        best_idx = -1
        for idx, train in enumerate(train_data):
            dist = euclidean_distance_sq(q, train)
            if dist < min_dist:
                min_dist = dist
                best_idx = idx

def main():
    d = 20
    q_count = 1000
    
    # Khởi tạo hạt giống ngẫu nhiên cố định
    random.seed(42)
    test_data = [[random.random() for _ in range(d)] for _ in range(q_count)]

    sizes = [1000, 10000, 100000]
    times = []

    print(f"{'n':<10}{'T(n) (s)':<15}{'Tỉ lệ T(10n)/T(n)':<20}")
    print("-" * 45)

    for i, n in enumerate(sizes):
        random.seed(42 + i)
        train_data = [[random.random() for _ in range(d)] for _ in range(n)]

        # Với n = 10^5, đo 100 mẫu rồi nhân 10 để tránh phải chờ lâu
        if n == 100000:
            current_queries = test_data[:100]
            multiplier = 10
        else:
            current_queries = test_data
            multiplier = 1

        start = time.perf_counter()
        classify_all(train_data, current_queries)
        elapsed = (time.perf_counter() - start) * multiplier

        times.append(elapsed)
        if i == 0:
            print(f"{n:<10}{elapsed:<15.4f}{'-':<20}")
        else:
            ratio = times[i] / times[i-1]
            print(f"{n:<10}{elapsed:<15.4f}{ratio:<20.2f}")

if __name__ == "__main__":
    main()