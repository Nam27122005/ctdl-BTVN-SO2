function is_prime(num::Int)
    if num < 2 return false end
    if num == 2 || num == 3 return true end
    if num % 2 == 0 || num % 3 == 0 return false end
    for i in 5:6:isqrt(num)
        if num % i == 0 || num % (i + 2) == 0 return false end
    end
    return true
end

function method1(n::Int, print_list::Bool)
    count = 0
    total_sum = Int64(0)
    primes = Int[]

    time_sec = @elapsed begin
        for i in 2:n
            if is_prime(i)
                count += 1
                total_sum += i
                if print_list push!(primes, i) end
            end
        end
    end

    duration_ms = time_sec * 1000
    tong_str = n == 1000000 ? ", Tong = $total_sum" : ""
    if print_list
        println(join(primes, " "), " ($count so) [Cach 1: $(round(duration_ms, digits=2)) ms]")
    else
        println("So luong = $count$tong_str [Cach 1: $(round(duration_ms, digits=2)) ms]")
    end
end

function method2(n::Int, print_list::Bool)
    count = 0
    total_sum = Int64(0)
    primes = Int[]

    time_sec = @elapsed begin
        is_prime_arr = trues(n)
        if n >= 1 is_prime_arr[1] = false end
        
        for p in 2:isqrt(n)
            if is_prime_arr[p]
                for i in (p*p):p:n
                    is_prime_arr[i] = false
                end
            end
        end

        for p in 2:n
            if is_prime_arr[p]
                count += 1
                total_sum += p
                if print_list push!(primes, p) end
            end
        end
    end

    duration_ms = time_sec * 1000
    tong_str = n == 1000000 ? ", Tong = $total_sum" : ""
    if print_list
        println(join(primes, " "), " ($count so) [SANG: $(round(duration_ms, digits=2)) ms]")
    else
        println("So luong = $count$tong_str [SANG: $(round(duration_ms, digits=2)) ms]")
    end
end

# Chạy warm-up JIT
method1(10, false)
method2(10, false)

tests = [30, 100, 1000, 10000, 100000, 1000000]
for n in tests
    println("--- Test n = $n ---")
    method1(n, n == 30)
    method2(n, n == 30)
    println()
end