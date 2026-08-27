def count_and_sum(n: int):
    temp = n
    count = 0
    sum_digits = 0
    
    # Tách từng chữ số bằng chia lấy nguyên //= 10
    while temp > 0:
        sum_digits += temp % 10
        temp //= 10
        count += 1
        
    return count, sum_digits

# Mảng test case tự động chạy
test_cases = [7, 100, 987654321, 1000000000, 1000000000000000000]

for n in test_cases:
    count, sum_d = count_and_sum(n)
    print(f"{n} -> {count} {sum_d}")
