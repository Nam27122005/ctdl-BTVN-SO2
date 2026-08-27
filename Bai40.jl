function kadane_with_indices(a)
    if isempty(a)
        return
    end

    max_sum = a[1]
    cur_sum = a[1]
    best_start = 1
    best_end = 1
    cur_start = 1

    for i in 2:length(a)
        if cur_sum < 0
            cur_sum = a[i]
            cur_start = i
        else
            cur_sum += a[i]
        end

        if cur_sum > max_sum
            max_sum = cur_sum
            best_start = cur_start
            best_end = i
        end
    end

    # Julia mặc định đánh số từ 1 (1-indexed)
    println("tổng $max_sum, đoạn [$best_start..$best_end]")
end

test_cases = [
    [4, -3, 5, -2, -1, 2, 6, -9],
    [-5, -2, -9],
    [-2, 1, -3, 4, -1, 2, 1, -5, 4],
    [1, 2, 3, 4]
]

for test in test_cases
    kadane_with_indices(test)
end
