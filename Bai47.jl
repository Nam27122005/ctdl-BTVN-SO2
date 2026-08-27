# Hàm tính khoảng cách Euclid
function euclidean_distance(a, b)
    return sqrt(sum((a .- b).^2))
end

function main()
    # 1. Dữ liệu tập huấn luyện mẫu (Sử dụng NamedTuple)
    dataset = [
        (features = [1.2, 3.4], label = "Hoa_Hong"),
        (features = [1.5, 3.1], label = "Hoa_Hong"),
        (features = [8.5, 7.2], label = "Hoa_Lan"),
        (features = [8.0, 7.5], label = "Hoa_Lan")
    ]

    # 2. Dữ liệu test mẫu
    test_cases = [
        [1.3, 3.2],
        [8.2, 7.3]
    ]

    # 3. Logic tìm kiếm
    for pt in test_cases
        min_dist = Inf
        best_idx = -1
        best_label = ""

        for (i, data) in enumerate(dataset)
            dist = euclidean_distance(pt, data.features)
            if dist < min_dist
                min_dist = dist
                best_idx = i
                best_label = data.label
            end
        end

        # In kết quả
        dist_rounded = round(min_dist, digits=4)
        println("$(best_label) - mẫu $(best_idx), khoảng cách $(dist_rounded)")
    end
end

main()