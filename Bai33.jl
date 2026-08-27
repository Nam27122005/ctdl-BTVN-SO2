function count_and_sum(n::Int64)
    temp = n
    count = 0
    sum_digits = 0
    
    while temp > 0
        sum_digits += temp % 10
        temp = fld(temp, 10) # Chia lấy phần nguyên
        count += 1
    end
    
    return count, sum_digits
end

test_cases = [7, 100, 987654321, 1000000000, 1000000000000000000]

for n in test_cases
    count, sum_d = count_and_sum(n)
    println("$n -> $count $sum_d")
end