def reverse_num(n: int) -> int:
    sign = -1 if n < 0 else 1
    temp = abs(n)
    rev = 0
    while temp > 0:
        rev = rev * 10 + temp % 10
        temp //= 10
    return sign * rev

# Danh sách bộ test
tests = [12345, 1000, 7, -123, 2147483647]

for n in tests:
    print(f"Input: {n} => Result: {reverse_num(n)}")
    