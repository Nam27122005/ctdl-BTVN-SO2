import sys

sys.stdout.reconfigure(encoding='utf-8')

def fib_recursive(n, counter):
    counter[0] += 1
    if n == 1 or n == 2:
        return 1
    return fib_recursive(n - 1, counter) + fib_recursive(n - 2, counter)

def fib_memo(n, memo=None):
    if memo is None:
        memo = {}
    if n == 1 or n == 2:
        return 1
    if n not in memo:
        memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo)
    return memo[n]

def fib_iterative(n):
    if n == 1 or n == 2:
        return 1
    prev2, prev1 = 1, 1
    for _ in range(3, n + 1):
        curr = prev1 + prev2
        prev2, prev1 = prev1, curr
    return prev1

def solve(n):
    print(f"Test n = {n}:")
    if n > 92:
        print("  -> Lỗi: Tràn kiểu long long! (n > 92)\n")
        return
        
    print(f"  -> F = {fib_iterative(n)} (Cách Lặp / Ghi nhớ)")
    
    if n <= 35:
        counter = [0] # Dùng list để truyền tham chiếu trong Python
        fib_recursive(n, counter)
        print(f"  -> Số lời gọi (Đệ quy): {counter[0]}\n")
    else:
        print("  -> (Bỏ qua chạy đệ quy thuần vì n quá lớn)\n")

test_cases = [10, 20, 30, 92, 93]
for n in test_cases:
    solve(n)