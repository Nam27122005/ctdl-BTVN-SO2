function is_perfect_square(n::Int64)
    if n < 0
        return "NO"
    end
    
    left = 0
    right = 10^9
    
    while left <= right
        # Dùng fld để chia lấy phần nguyên
        mid = fld(left + right, 2) 
        sq = mid * mid
        
        if sq == n
            return "YES"
        elseif sq < n
            left = mid + 1
        else
            right = mid - 1
        end
    end
    
    return "NO"
end

# Mảng chứa các số tự động test
test_cases = [0, 1, 2, 15, 16, 144, 2147395600, 999999999999, 1000000000000]
for n in test_cases
    println("$n -> $(is_perfect_square(n))")
end
