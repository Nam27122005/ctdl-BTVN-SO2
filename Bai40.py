import sys

# Sửa lỗi font tiếng Việt trên terminal Windows
sys.stdout.reconfigure(encoding='utf-8')

def kadane_with_indices(a):
    if not a:
        return

    max_sum = a[0]
    cur_sum = a[0]
    best_start = 0
    best_end = 0
    cur_start = 0

    for i in range(1, len(a)):
        if cur_sum < 0:
            cur_sum = a[i]
            cur_start = i
        else:
            cur_sum += a[i]

        # Dùng dấu > để ưu tiên đoạn xuất hiện sớm hơn
        if cur_sum > max_sum:
            max_sum = cur_sum
            best_start = cur_start
            best_end = i

    # Quy đổi sang 1-indexed bằng cách + 1
    print(f"tổng {max_sum}, đoạn [{best_start + 1}..{best_end + 1}]")

test_cases = [
    [4, -3, 5, -2, -1, 2, 6, -9],
    [-5, -2, -9],
    [-2, 1, -3, 4, -1, 2, 1, -5, 4],
    [1, 2, 3, 4]
]

for test in test_cases:
    kadane_with_indices(test)