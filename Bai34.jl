function reverse_num(n::Int)
    sign = n < 0 ? -1 : 1
    temp = abs(n)
    rev = 0
    while temp > 0
        rev = rev * 10 + temp % 10
        temp = div(temp, 10)
    end
    return sign * rev
end

# Danh sách bộ test
tests = [12345, 1000, 7, -123, 2147483647]

for n in tests
    println("Input: $n => Result: $(reverse_num(n))")
end