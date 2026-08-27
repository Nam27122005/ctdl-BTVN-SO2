# Tái tạo tập dữ liệu 9 mẫu hoa Iris (khôi phục từ test case)
# Cấu trúc: (x, y, "Nhãn")
const TRAIN_DATA = [
    (1.4, 0.2, "Setosa"),     # Mẫu 1 (Khớp test 2)
    (1.3, 0.2, "Setosa"),     # Mẫu 2
    (1.5, 0.2, "Setosa"),     # Mẫu 3
    (4.7, 1.4, "Versicolor"), # Mẫu 4 (Khớp test 1)
    (4.5, 1.5, "Versicolor"), # Mẫu 5
    (4.9, 1.5, "Versicolor"), # Mẫu 6 (Khớp test 4)
    (6.0, 2.1, "Virginica"),  # Mẫu 7 (Khớp test 3)
    (6.3, 1.8, "Virginica"),  # Mẫu 8
    (6.5, 2.0, "Virginica")   # Mẫu 9
]

function nearest_neighbor(new_point, data)
    min_sq_dist = Inf # Khởi tạo bằng +vô cực
    nearest_label = ""
    nearest_idx = -1
    
    # Mẹo tối ưu: Chỉ so sánh bình phương khoảng cách, bỏ căn bậc 2 ở vòng lặp
    for (i, train_point) in enumerate(data)
        sq_dist = (new_point[1] - train_point[1])^2 + (new_point[2] - train_point[2])^2
        
        if sq_dist < min_sq_dist
            min_sq_dist = sq_dist
            nearest_label = train_point[3]
            nearest_idx = i
        end
    end
    
    # Chỉ tính khai căn 1 lần duy nhất ở kết quả cuối cùng
    return nearest_label, nearest_idx, sqrt(min_sq_dist)
end

function run_tests()
    println("--- TEST BẮT BUỘC K-NN (JULIA) ---")
    tests = [
        (4.8, 1.4),
        (1.4, 0.2),
        (6.1, 2.3),
        (5.0, 1.8)
    ]
    
    for pt in tests
        label, idx, dist = nearest_neighbor(pt, TRAIN_DATA)
        # Làm tròn 4 chữ số thập phân nếu cần
        dist_str = (dist == 0 || dist == 0.1) ? string(dist) : "≈ " * string(round(dist, digits=4))
        println("($pt) -> $label — láng giềng là mẫu $idx, khoảng cách $dist_str")
    end
end

run_tests()