using Random

# 1. THUẬT TOÁN CỬA SỔ TRƯỢT O(n)
function max_sliding_window(arr, k)
    n = length(arr)
    if k > n || k <= 0
        println("Lỗi: k phải nằm trong khoảng [1, n]")
        return nothing, nothing
    end

    current_sum = Int64(sum(arr[1:k]))
    max_sum = current_sum
    start_idx = 1

    for i in (k + 1):n
        current_sum += arr[i] - arr[i - k]
        if current_sum > max_sum
            max_sum = current_sum
            start_idx = i - k + 1
        end
    end

    return max_sum, start_idx
end

# 2. THUẬT TOÁN NGÂY THƠ O(n*k) (Để so sánh thời gian)
function max_sliding_window_naive(arr, k)
    n = length(arr)
    max_sum = typemin(Int64)
    start_idx = 1

    for i in 1:(n - k + 1)
        current_sum = Int64(sum(arr[i:(i + k - 1)]))
        if current_sum > max_sum
            max_sum = current_sum
            start_idx = i
        end
    end

    return max_sum, start_idx
end

# 3. CHƯƠNG TRÌNH KIỂM THỬ BẮT BUỘC
function run_mandatory_tests()
    println("--- TEST BẮT BUỘC (JULIA) ---")
    tests = [
        (9, 4, [1, 4, 2, 10, 2, 3, 1, 0, 20], 24, 6),
        (4, 2, [-3, -1, -4, -1], -4, 1),
        (3, 3, [5, 5, 5], 15, 1)
    ]

    for (n, k, arr, exp_sum, exp_pos) in tests
        s, pos = max_sliding_window(arr, k)
        if s == exp_sum && pos == exp_pos
            println("ĐẠT: tổng $s, bắt đầu tại vị trí $pos")
        else
            println("LỖI: Kỳ vọng ($exp_sum, $exp_pos) nhưng thu được ($s, $pos)")
        end
    end
end

# 4. ĐO THỜI GIAN VỚI n = 10^6, k = 1000
function timing_benchmark()
    println("\n--- ĐO THỜI GIAN (n = 1.000.000, k = 1.000) ---")
    n, k = 1_000_000, 1_000
    arr = rand(-10^9:10^9, n)

    # Warm-up JIT compiler
    max_sliding_window(arr[1:100], 10)
    max_sliding_window_naive(arr[1:100], 10)

    t_opt = @elapsed s1, pos1 = max_sliding_window(arr, k)
    println("Cửa sổ trượt O(n): $(round(t_opt, digits=6))s | Kết quả: tổng $s1 tại $pos1")

    # Chỉ chạy 10.000 phần tử đầu cho thuật toán ngây thơ để tránh treo máy
    n_sub = 10_000
    t_naive = @elapsed max_sliding_window_naive(arr[1:n_sub], k)
    println("Ngây thơ O(n*k) (ước tính mẫu $n_sub phần tử): $(round(t_naive * (n/n_sub), digits=2))s")
end

run_mandatory_tests()
timing_benchmark()