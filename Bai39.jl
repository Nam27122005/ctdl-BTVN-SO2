# ==========================================
# CÁC HÀM TÍNH TỔNG ĐOẠN CON LỚN NHẤT
# ==========================================

# Cách 1: Duyệt mọi đoạn và tính tổng lại từ đầu - Độ phức tạp O(n^3)
function max_subarray_n3(arr)
    n = length(arr)
    best = arr[1] # Khởi tạo bằng phần tử đầu để bắt lỗi toàn số âm
    for i in 1:n
        for j in i:n
            current_sum = 0
            for k in i:j
                current_sum += arr[k]
            end
            best = max(best, current_sum)
        end
    end
    return best
end

# Cách 2: Cộng dồn - Độ phức tạp O(n^2)
function max_subarray_n2(arr)
    n = length(arr)
    best = arr[1]
    for i in 1:n
        current_sum = 0
        for j in i:n
            current_sum += arr[j]
            best = max(best, current_sum)
        end
    end
    return best
end

# Cách 3: Thuật toán Kadane - Độ phức tạp O(n)
function max_subarray_kadane(arr)
    n = length(arr)
    best = arr[1]
    current_max = arr[1]
    
    for i in 2:n
        current_max = max(arr[i], current_max + arr[i])
        best = max(best, current_max)
    end
    return best
end


# ==========================================
# CHƯƠNG TRÌNH KIỂM THỬ
# ==========================================

function run_mandatory_tests()
    println("--- TEST BẮT BUỘC ---")
    tests = [
        ([4, -3, 5, -2, -1, 2, 6, -9], 11),
        ([-5, -2, -9], -2),
        ([1, 2, 3, 4], 10),
        ([-2, 1, -3, 4, -1, 2, 1, -5, 4], 6),
        ([0, -1, 0], 0)
    ]
    
    for (arr, expected) in tests
        res1 = max_subarray_n3(arr)
        res2 = max_subarray_n2(arr)
        res3 = max_subarray_kadane(arr)
        
        if res1 == res2 == res3 == expected
            println("ĐẠT: Mảng $arr -> Kết quả: $expected")
        else
            println("LỖI: Mảng $arr | Kỳ vọng: $expected | C1:$res1, C2:$res2, C3:$res3")
        end
    end
end

function auto_test()
    println("\n--- KIỂM THỬ TỰ ĐỘNG (1000 TESTS) ---")
    for _ in 1:1000
        n = rand(1:50)
        arr = rand(-50:50, n)
        
        ans1 = max_subarray_n3(arr)
        ans2 = max_subarray_n2(arr)
        ans3 = max_subarray_kadane(arr)
        
        if !(ans1 == ans2 == ans3)
            println("LỆCH KẾT QUẢ TẠI MẢNG: ", arr)
            println("O(n^3): $ans1 | O(n^2): $ans2 | O(n): $ans3")
            return
        end
    end
    println("OK - Toàn bộ 1000 mảng ngẫu nhiên đều khớp kết quả giữa 3 cách!")
end

function timing_test()
    println("\n--- BẢNG THỜI GIAN VÀ ĐÁNH GIÁ TỈ LỆ T(2n)/T(n) ---")
    ns = [200, 400, 800]
    
    # Chạy mồi (warm-up) để Julia biên dịch hàm, giúp đo thời gian chính xác hơn
    max_subarray_n3([1,2]); max_subarray_n2([1,2]); max_subarray_kadane([1,2])
    
    times_n3 = Float64[]
    times_n2 = Float64[]
    times_n1 = Float64[]
    
    for n in ns
        arr = rand(-50:50, n)
        
        t3 = @elapsed max_subarray_n3(arr)
        t2 = @elapsed max_subarray_n2(arr)
        t1 = @elapsed max_subarray_kadane(arr)
        
        push!(times_n3, t3)
        push!(times_n2, t2)
        push!(times_n1, t1)
        
        println("n = $(lpad(n, 3)) | O(n^3): $(round(t3, digits=6))s | O(n^2): $(round(t2, digits=6))s | O(n): $(round(t1, digits=6))s")
    end
    
    println("\nSo sánh tỉ lệ T(2n)/T(n):")
    println("O(n^3) (Dự đoán ~8x): Từ 200->400 tăng $(round(times_n3[2]/times_n3[1], digits=2)) lần | Từ 400->800 tăng $(round(times_n3[3]/times_n3[2], digits=2)) lần")
    println("O(n^2) (Dự đoán ~4x): Từ 200->400 tăng $(round(times_n2[2]/times_n2[1], digits=2)) lần | Từ 400->800 tăng $(round(times_n2[3]/times_n2[2], digits=2)) lần")
    println("O(n)   (Dự đoán ~2x): Từ 200->400 tăng $(round(times_n1[2]/times_n1[1], digits=2)) lần | Từ 400->800 tăng $(round(times_n1[3]/times_n1[2], digits=2)) lần")
end

# Thực thi các hàm
run_mandatory_tests()
auto_test()
timing_test()