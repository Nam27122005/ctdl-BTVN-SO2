using Random
using Printf

function euclidean_distance_sq(u, v)
    s = 0.0
    @inbounds for i in 1:length(u)
        diff = u[i] - v[i]
        s += diff * diff
    end
    return s
end

function classify_all(train_data, test_data)
    for q in test_data
        min_dist = Inf
        best_idx = -1
        for (i, train) in enumerate(train_data)
            dist = euclidean_distance_sq(q, train)
            if dist < min_dist
                min_dist = dist
                best_idx = i
            end
        end
    end
end

# Lần chạy mồi Warm-up kích hoạt JIT Compiler
dummy_train = [[1.0, 2.0], [3.0, 4.0]]
dummy_test = [[1.5, 2.5]]
classify_all(dummy_train, dummy_test)

# Thiết lập thông số chính
d = 20
q_count = 1000
Random.seed!(42)

test_data = [rand(d) for _ in 1:q_count]
sizes = [1000, 10000, 100000]
times = Float64[]

println(rpad("n", 10), rpad("T(n) (s)", 15), rpad("Tỉ lệ T(10n)/T(n)", 20))
println("-"^45)

for (idx, n) in enumerate(sizes)
    Random.seed!(42 + idx)
    train_data = [rand(d) for _ in 1:n]

    t = @elapsed classify_all(train_data, test_data)
    push!(times, t)

    if idx == 1
        println(rpad(n, 10), rpad(round(t, digits=4), 15), rpad("-", 20))
    else
        ratio = times[idx] / times[idx-1]
        println(rpad(n, 10), rpad(round(t, digits=4), 15), rpad(round(ratio, digits=2), 20))
    end
end