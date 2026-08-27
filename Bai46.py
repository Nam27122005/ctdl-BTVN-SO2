import math

# Tái tạo tập dữ liệu 9 mẫu
TRAIN_DATA = [
    (1.4, 0.2, "Setosa"),     # 1
    (1.3, 0.2, "Setosa"),     # 2
    (1.5, 0.2, "Setosa"),     # 3
    (4.7, 1.4, "Versicolor"), # 4
    (4.5, 1.5, "Versicolor"), # 5
    (4.9, 1.5, "Versicolor"), # 6
    (6.0, 2.1, "Virginica"),  # 7
    (6.3, 1.8, "Virginica"),  # 8
    (6.5, 2.0, "Virginica")   # 9
]

def nearest_neighbor(new_point, data):
    min_sq_dist = float('inf')  # Khởi tạo bằng +vô cực
    nearest_label = ""
    nearest_idx = -1
    
    for i, train_point in enumerate(data):
        # Tính bình phương khoảng cách (x1-x2)^2 + (y1-y2)^2
        sq_dist = (new_point[0] - train_point[0])**2 + (new_point[1] - train_point[1])**2
        
        # Cập nhật ĐỒNG THỜI khoảng cách min, nhãn và chỉ số
        if sq_dist < min_sq_dist:
            min_sq_dist = sq_dist
            nearest_label = train_point[2]
            nearest_idx = i + 1  # Cộng 1 vì Python đếm từ 0
            
    return nearest_label, nearest_idx, math.sqrt(min_sq_dist)

def run_tests():
    print("--- TEST BẮT BUỘC K-NN (PYTHON) ---")
    tests = [(4.8, 1.4), (1.4, 0.2), (6.1, 2.3), (5.0, 1.8)]
    
    for pt in tests:
        label, idx, dist = nearest_neighbor(pt, TRAIN_DATA)
        if dist in [0.0, 0.1]:
            dist_str = f"{dist:g}"
        else:
            dist_str = f"≈ {dist:.4f}"
            
        print(f"({pt[0]}, {pt[1]}) -> {label} — láng giềng là mẫu {idx}, khoảng cách {dist_str}")

if __name__ == "__main__":
    run_tests()