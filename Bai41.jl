# NHAN XET: 
# Neu bo gioi han n <= 18 va |ai| <= 10, Julia ho tro san BigInt 
# giong Python (bang viec ep kieu hoc goi hang) de tranh OverFlowError ma C++ se vap phai.

function max_product_On(arr::Vector{Int})
    if isempty(arr) return 0 end
    
    max_so_far = arr[1]
    max_ending_here = arr[1]
    min_ending_here = arr[1]
    
    # Julia chay chi so tu 2 den n
    for i in 2:length(arr)
        x = arr[i]
        
        if x < 0
            max_ending_here, min_ending_here = min_ending_here, max_ending_here
        end
        
        max_ending_here = max(x, max_ending_here * x)
        min_ending_here = min(x, min_ending_here * x)
        
        max_so_far = max(max_so_far, max_ending_here)
    end
    
    return max_so_far
end

function max_product_On2(arr::Vector{Int})
    if isempty(arr) return 0 end
    
    max_so_far = arr[1]
    
    for i in 1:length(arr)
        current_product = 1
        for j in i:length(arr)
            current_product *= arr[j]
            max_so_far = max(max_so_far, current_product)
        end
    end
    
    return max_so_far
end

tests = [
    [2, 3, -2, 4],
    [-2, 0, -1],
    [-2, 3, -4],
    [0, -3, 0, -2, 0],
    [-1, -2, -3, 0, 1],
    [2, -5, -2, -4, 3]
]

for test in tests
    res_On = max_product_On(test)
    res_On2 = max_product_On2(test)
    khop = res_On == res_On2 ? " (KHOP)" : " (LECH)"
    
    println("Mang: $test")
    println(" -> Ket qua O(n):   $res_On")
    println(" -> Doi chieu O(n^2): $res_On2$khop\n")
end
