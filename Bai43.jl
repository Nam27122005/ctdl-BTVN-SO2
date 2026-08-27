# 1. Đệ quy thuần
function fib_recursive(n::Int, counter::Ref{Int})
    counter[] += 1
    if n == 1 || n == 2
        return 1
    end
    return fib_recursive(n - 1, counter) + fib_recursive(n - 2, counter)
end

# 2. Ghi nhớ
function fib_memo_helper(n::Int, memo::Dict{Int, Int64})
    if n == 1 || n == 2
        return 1
    end
    if haskey(memo, n)
        return memo[n]
    end
    memo[n] = fib_memo_helper(n - 1, memo) + fib_memo_helper(n - 2, memo)
    return memo[n]
end

function fib_memo(n::Int)
    memo = Dict{Int, Int64}()
    return fib_memo_helper(n, memo)
end

# 3. Lặp
function fib_iterative(n::Int)
    if n == 1 || n == 2
        return 1
    end
    prev2::Int64 = 1
    prev1::Int64 = 1
    curr::Int64 = 1
    for i in 3:n
        curr = prev1 + prev2
        prev2 = prev1
        prev1 = curr
    end
    return curr
end

function solve(n::Int)
    println("Test n = $n:")
    if n > 92
        println("  -> Lỗi: Tràn kiểu long long! (n > 92)\n")
        return
    end
    
    println("  -> F = $(fib_iterative(n)) (Cách Lặp / Ghi nhớ)")
    
    if n <= 35
        counter = Ref(0) # Dùng Ref để truyền tham chiếu trong Julia
        fib_recursive(n, counter)
        println("  -> Số lời gọi (Đệ quy): $(counter[])\n")
    else
        println("  -> (Bỏ qua chạy đệ quy thuần vì n quá lớn)\n")
    end
end

test_cases = [10, 20, 30, 92, 93]
for n in test_cases
    solve(n)
end