def is_perfect_square(n: int) -> str:
    if n < 0:
        return "NO"
        
    left = 0
    right = 10**9
    
    while left <= right:
        mid = (left + right) // 2
        sq = mid * mid
        
        if sq == n:
            return "YES"
        elif sq < n:
            left = mid + 1
        else:
            right = mid - 1
            
    return "NO"

# Test với một số giá trị trong ảnh
test_cases = [0, 1, 2, 15, 16, 144, 2147395600, 999999999999, 1000000000000]
for n in test_cases:
    print(f"{n}: {is_perfect_square(n)}")
    