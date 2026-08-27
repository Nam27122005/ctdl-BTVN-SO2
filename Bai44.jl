using Random

function selection_sort!(arr)
    n = length(arr)
    for i in 1:n-1
        min_idx = i
        for j in i+1:n
            if arr[j] < arr[min_idx]
                min_idx = j
            end
        end
        arr[i], arr[min_idx] = arr[min_idx], arr[i]
    end
end

# LẦN CHẠY MỒI (WARM-UP): Kích hoạt JIT Compiler trước khi bấm giờ chính thức
dummy = [3, 2, 1]
selection_sort!(dummy)

function measure_time(n; runs=3)
    best_time = Inf
    for _ in 1:runs
        arr = rand(1:10000, n)
        t = @elapsed selection_sort!(arr)
        best_time = min(best_time, t)
    end
    return best_time
end

sizes = [500, 1000, 2000, 4000]
times = Float64[]

println(rpad("n", 8), rpad("Thời gian T(n) (s)", 22), rpad("Tỉ lệ T(2n)/T(n)", 20))
println("-"^50)

for i in 1:length(sizes)
    t = measure_time(sizes[i])
    push!(times, t)
    if i == 1
        println(rpad(sizes[i], 8), rpad(round(t, digits=6), 22), rpad("-", 20))
    else
        ratio = times[i] / times[i-1]
        println(rpad(sizes[i], 8), rpad(round(t, digits=6), 22), rpad(round(ratio, digits=2), 20))
    end
end