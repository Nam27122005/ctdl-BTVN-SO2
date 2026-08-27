function check_sorted(arr)
    n = length(arr)
    strict = true
    non_decreasing = true
    
    # Julia chạy chỉ số từ 1 đến n - 1
    for i in 1:(n - 1)
        if arr[i] >= arr[i+1]
            strict = false
        end
        if arr[i] > arr[i+1]
            non_decreasing = false
        end
        
        # Thoát sớm
        if !strict && !non_decreasing
            break
        end
    end
    
    strict_str = strict ? "YES" : "NO"
    non_dec_str = non_decreasing ? "YES" : "NO"
    
    println("nghiem ngat: $strict_str - khong giam: $non_dec_str")
end

tests = [
    [1, 2, 2, 5, 9],
    [1, 3, 2],
    [5],
    [2, 2, 2]
]

for test in tests
    print("Mang $test => ")
    check_sorted(test)
end